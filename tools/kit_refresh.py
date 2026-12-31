#!/usr/bin/env python3
"""For whoever makes a new version of the kit: brings the files that follow from a tested build up to date.

  python3 tools/kit_refresh.py --tested <folder> [--version 1.2] [--profile <folder>/run_123.fxpg]

  --tested   the source folder of the tested build: app/generated (after the passes) and app/src/cpu/native13 with the
             complete native functions the recipes were made from
  --version  the new version, set in kit.txt, INSTRUCTIONS.txt and the two README files
  --profile  the recorded play of the tested build; next to it run_123.prepass.fxpg and functions.txt.gz

Writes:
  app/src/cpu/native13_names.h   the functions those natives name. tools/native13_make.py writes the natives after the
                                 passes have run; the passes must know their names before (leaf_dead_stores.py,
                                 dead_ctx_defs.py: what a native names may be called from code they do not see).
  app/expected_code.txt          a SHA-256 of every generated file. tools/kit_check.py compares a new build with it.
  .gitignore                     the natives made on the user's PC: never in the repository
None of them holds game code. It ends with tools/kit_check.py's check. All steps: tools/NEW-VERSION.md."""
import argparse, glob, os, re, shutil, sys
import kit_check
ROOT = kit_check.ROOT
ADDRESS = re.compile(r'(?<![0-9A-Fa-f])(8[23][0-9A-Fa-f]{6})(?![0-9A-Fa-f])')


def rewrite(path, change):
    path = os.path.join(ROOT, path)
    with open(path, encoding='utf-8', newline='') as f:
        old = f.read()
    with open(path, 'w', encoding='utf-8', newline='') as f:
        f.write(change(old))


def set_version(version):
    if not re.fullmatch(r'\d+(\.\d+)+', version):
        sys.exit('ERROR: kit_refresh: --version %s: a number such as 1.2' % version)
    rewrite('kit.txt', lambda t: re.sub(r'(?m)^VERSION=.*$', 'VERSION=' + version, t))
    for path, patterns in kit_check.VERSION_IN.items():
        for pattern in patterns:
            rewrite(path, lambda t: re.sub(pattern, lambda m: m[0].replace(m[1], version), t, count=1))


def set_profile(profile):
    name = os.path.basename(profile)[:-len('.fxpg')]
    folder, pgo = os.path.dirname(os.path.abspath(profile)), os.path.join(ROOT, 'pgo')
    files = [name + '.fxpg', name + '.prepass.fxpg', 'functions.txt.gz']
    for f in files:
        if not os.path.isfile(os.path.join(folder, f)):
            sys.exit('ERROR: kit_refresh: no %s in %s' % (f, folder))
    if os.path.realpath(folder) != os.path.realpath(pgo):
        for f in files:
            shutil.copyfile(os.path.join(folder, f), os.path.join(pgo, f))
    for f in glob.glob(os.path.join(pgo, 'run_*.fxpg')):
        if os.path.basename(f) not in files:
            os.remove(f)
    rewrite('kit.txt', lambda t: re.sub(r'(?m)^PROFILE=.*$', 'PROFILE=' + name, t))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--tested', required=True)
    ap.add_argument('--version')
    ap.add_argument('--profile')
    a = ap.parse_args()
    gen, natives = os.path.join(a.tested, 'app', 'generated'), os.path.join(a.tested, 'app', 'src', 'cpu', 'native13')
    if a.version:
        set_version(a.version)
    if a.profile:
        set_profile(a.profile)
    starts, named = set(), set()
    for path in glob.glob(os.path.join(gen, 'default', '*_recomp*.cpp')):
        starts |= set(re.findall(r'^DEFINE_REX_FUNC\(sub_([0-9A-F]{8})\)', open(path, encoding='utf-8').read(), re.M))
    for path in glob.glob(os.path.join(gen, 'default', '*_init.cpp')):
        for address, name in re.findall(r'\{ 0x([0-9A-Fa-f]{8}), (\w+) \},', open(path, encoding='utf-8').read()):
            starts.add(address.upper())
            if not name.startswith('sub_'):
                named.add(name)
    addresses, words = set(), set()
    recipes = kit_check.recipes()
    for name in recipes:
        with open(os.path.join(natives, name + '.cpp'), encoding='utf-8') as f:  # missing: stop here
            text = f.read()
        addresses |= {x.upper() for x in ADDRESS.findall(text)} & starts
        words |= set(re.findall(r'\b[A-Za-z_]\w*\b', text)) & named
    names = ['sub_' + x for x in sorted(addresses)] + sorted(words)
    with open(kit_check.NAMES, 'w', encoding='utf-8', newline='\n') as f:
        f.write('// Made by tools/kit_refresh.py (it says why): the functions named by the natives of app/native13_recipes.\n'
                '// Only comments: the passes that look for names read them, the compiler and direct_calls.py do not.\n')
        for i in range(0, len(names), 6):
            f.write('// ' + ' '.join(names[i:i + 6]) + '\n')
    sums = kit_check.code_sums(gen)
    with open(kit_check.EXPECTED, 'w', encoding='utf-8', newline='\n') as f:
        f.writelines('%s  %s\n' % (sums[k], k) for k in sorted(sums))
    rewrite('.gitignore', lambda t: re.sub(r'(?m)^/app/src/cpu/native13/.*\n?', '', t).rstrip('\n') + '\n'
            + ''.join('/app/src/cpu/native13/%s.cpp\n' % x for x in recipes))
    print('kit_refresh: %d natives, %d names, %d generated files' % (len(recipes), len(names), len(sums)))
    bad = kit_check.check_kit()
    if bad:
        sys.exit('ERROR: kit_check: ' + '\n  '.join(bad))
    print('kit_check: good')


if __name__ == '__main__':
    main()
