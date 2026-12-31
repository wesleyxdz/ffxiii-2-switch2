#!/usr/bin/env python3
"""Checks the kit, so that a mistake shows in seconds and not in a slower or different game.

  python3 tools/kit_check.py                 the files of the kit fit together (run it before a release)
  python3 tools/kit_check.py --code <folder> the generated code (app/generated) is that of the tested build
  python3 tools/kit_check.py --log <file>    the compiler found the recorded profile (the build's output)

The version and the profile are in kit.txt. A changed code generator, pass or native changes the generated code: test
that build, then run tools/kit_refresh.py on it. To build with changes of your own: KIT_ANY_CODE=1."""
import argparse, glob, hashlib, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
NAMES = os.path.join(ROOT, 'app', 'src', 'cpu', 'native13_names.h')
EXPECTED = os.path.join(ROOT, 'app', 'expected_code.txt')
CODE = ('.cpp', '.h', '.inc', '.c')
# Where the version is written out for a reader (everything else reads kit.txt).
VERSION_IN = {'INSTRUCTIONS.txt': (r'RECOMP ([\d.]+):', r'Version: ([\d.]+)'),
              '.github/README.md': (r'version ([\d.]+) ',), '.github/README.nl.md': (r'versie ([\d.]+) ',)}


def settings():
    out = {}
    for line in open(os.path.join(ROOT, 'kit.txt'), encoding='utf-8'):
        line = line.split('#')[0].strip()
        if line:
            key, value = line.split('=', 1)
            out[key.strip()] = value.strip()
    return out


def recipes():
    return sorted(os.path.basename(p)[:-4] for p in glob.glob(os.path.join(ROOT, 'app', 'native13_recipes', '*.txt')))


def code_sums(gen):
    out = {}
    for d, _, files in os.walk(os.path.realpath(gen)):
        for name in files:
            if name.endswith(CODE):
                path = os.path.join(d, name)
                with open(path, 'rb') as f:
                    out[os.path.relpath(path, os.path.realpath(gen)).replace(os.sep, '/')] = hashlib.sha256(f.read()).hexdigest()
    return out


def check_kit():
    bad = []
    kit = settings()
    for path, patterns in VERSION_IN.items():
        text = open(os.path.join(ROOT, path), encoding='utf-8').read()
        for pattern in patterns:
            found = re.search(pattern, text)
            if not found or found[1] != kit['VERSION']:
                bad.append('%s says version %s, kit.txt %s' % (path, found[1] if found else '(none)', kit['VERSION']))
    want = {kit['PROFILE'] + '.fxpg', kit['PROFILE'] + '.prepass.fxpg', 'functions.txt.gz'}
    have = set(os.listdir(os.path.join(ROOT, 'pgo')))
    if want != have:
        bad.append('pgo/ must hold exactly %s; it holds %s' % (', '.join(sorted(want)), ', '.join(sorted(have))))
    names = set(open(NAMES, encoding='utf-8').read().split()) if os.path.isfile(NAMES) else set()
    missing = [x for x in recipes() if 'sub_' + x not in names]
    if missing:
        bad.append('app/src/cpu/native13_names.h misses %s: run tools/kit_refresh.py' % ' '.join(missing[:5]))
    if not os.path.isfile(EXPECTED):
        bad.append('no app/expected_code.txt: run tools/kit_refresh.py')
    return bad


def check_code(gen):
    want = dict(reversed(line.split()) for line in open(EXPECTED, encoding='utf-8'))
    have = code_sums(gen)
    bad = ['%s: %s' % (k, 'missing' if k not in have else 'not in the tested build' if k not in want else 'different')
           for k in sorted(want.keys() | have.keys()) if want.get(k) != have.get(k)]
    return ['%d of %d generated files are not those of the tested build:' % (len(bad), len(want))] + bad[:20] if bad else []


def check_log(path):
    text = open(path, encoding='utf-8', errors='replace').read()
    lost = len(re.findall('profile count data file not found', text))
    return ['%d files were compiled without the recorded profile (a slower game)' % lost] if lost else []


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--code')
    ap.add_argument('--log')
    a = ap.parse_args()
    if a.code and os.environ.get('KIT_ANY_CODE') == '1':
        print('kit_check: KIT_ANY_CODE=1: the generated code is not compared with the tested build')
        return
    bad = check_code(a.code) if a.code else check_log(a.log) if a.log else check_kit()
    if bad:
        sys.exit('ERROR: kit_check: ' + '\n  '.join(bad))
    print('kit_check: good (%s)' % ('the code of the tested build' if a.code else 'the profile was used' if a.log else 'the kit'))


if __name__ == '__main__':
    main()
