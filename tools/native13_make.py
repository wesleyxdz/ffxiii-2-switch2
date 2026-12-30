#!/usr/bin/env python3
"""Makes the native functions that follow the game's own code: from the code generated on this PC out of your own
default.xex, and a recipe (app/native13_recipes/<address>.txt) that says which of its lines go where and what we changed.
No translated game code is in the repository. Usage: native13_make.py <generated/default> <recipes> <output folder>"""
import glob, hashlib, os, re, sys
TOK = re.compile(r'ctx\.\w+|\w+|\s+|.')


def read_generated(gen):
    out = {}
    for path in sorted(glob.glob(os.path.join(gen, '*_recomp*.cpp'))):
        cur = None
        with open(path, encoding='utf-8') as f:
            for line in f:
                m = re.match(r'DEFINE_REX_FUNC\(sub_([0-9A-F]{8})\)', line)
                if m:
                    cur = out[m[1]] = []
                elif cur is not None:
                    if line.startswith('}'):
                        cur = None
                    else:
                        cur.append(line.rstrip('\n'))
    return out


def make(recipe, code):
    rules, out, start, want = {}, [], 0, ''
    for line in recipe.split('\n')[:-1]:
        op, arg = line[0], line[2:]
        if op == '@':
            want = arg.split()[1]
        elif op == 'R':
            a, b = arg.split('\t'); rules[a] = b
        elif op == '+':
            out.append(arg)
        elif op == '=':
            name, first, count = arg.split(); first, count = int(first), int(count); start = len(out)
            block = code[name][first:first + count]
            if len(block) != count:
                raise ValueError('sub_%s is shorter than the recipe expects' % name)
            out += [''.join(rules.get(t, t) for t in TOK.findall(x)) for x in block]
        elif op == '~':
            n, i, j, new = arg.split(' ', 3); t = TOK.findall(out[start + int(n)])
            t[int(i):int(j)] = [new]
            out[start + int(n)] = ''.join(t)
        else:
            raise ValueError('unknown line: ' + line)
    return '\n'.join(out), want


def main():
    gen, recipes, dest = sys.argv[1:4]
    code = read_generated(gen); done = wrote = 0; bad = []
    for path in sorted(glob.glob(os.path.join(recipes, '*.txt'))):
        name = os.path.basename(path)[:-4]
        with open(path, encoding='utf-8', newline='') as f:
            recipe = f.read()
        try:
            text, want = make(recipe, code)
            if hashlib.sha256(text.encode()).hexdigest() != want:
                raise ValueError('the result differs from the tested code')
        except (KeyError, IndexError, ValueError) as e:
            bad.append('%s: %s' % (name, e)); continue
        done += 1
        target = os.path.join(dest, name + '.cpp')
        if os.path.isfile(target):
            with open(target, encoding='utf-8', newline='') as f:
                if f.read() == text:
                    continue
        with open(target, 'w', encoding='utf-8', newline='') as f:
            f.write(text)
        wrote += 1
    if bad:
        sys.exit('ERROR: native13_make: %d recipes do not fit the generated code:\n  %s' % (len(bad), '\n  '.join(bad[:10])))
    print('native13_make: %d native functions, %d written' % (done, wrote))


if __name__ == '__main__':
    main()
