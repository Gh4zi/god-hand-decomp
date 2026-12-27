#!/usr/bin/env python3
"""Saved versions of functions that do not match yet (process/parked/): compiles all of them again, and says which became better.

    tools/dk.sh python3 tools/retry_parked.py [-v] [PATH...]       run it after a shared header has changed; -v also shows what stayed the same

It changes no source file. A version stands in process/parked/<unit>/<func>.cpp: <unit> is src/<unit>.cpp or src/modules/<unit>.cpp.
A complete file may also have the name of its unit, in a folder of several.
  - Without an #include it is one function or some of them: they take the places of these functions in the source file as it is now.
  - With one it is a complete file. An #include of the source file itself is left out: such a text is one function.
A static function that has only an address in the game (func_...) is known by the name of the text, <func>.cpp, and by its address in the comment
in front of it (func_000010E0 or 0x10E0); the source file still has the INCLUDE_ASM line of that address.
The best score that a text ever had, in any working copy, is kept in tools/store.py; "better" means better than that. A text that was not
compared before has nothing to be better than: it is listed as new. Compile errors are listed too, with the first one: often a header that is still missing.
"""
import argparse
import collections
import importlib
import json
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, os.path.join(ROOT, 'tools'))
import heavy  # noqa: E402
import store  # noqa: E402
T = importlib.import_module('try')

Row = collections.namedtuple('Row', 'path scores better new error')      # better: [(function, best score before, score now)]


def versions(root):
    top = os.path.join(root, 'process', 'parked')
    return sorted(os.path.relpath(os.path.join(d, f), root).replace(os.sep, '/') for d, _, fs in os.walk(top) for f in fs if f.endswith(('.cpp', '.c')))


def read(path):
    with open(path, encoding='utf-8') as f:
        return f.read()


def names_in(text):
    """The mangled names of the functions that this text defines: those of the game that it has a definition for."""
    import check_rules as R
    import image as im
    import given
    said = {d[0] for d in R.definitions(R.blank(text))}
    out = set()
    for n in im.names():
        for x in [f.name for f in im.load(n).funcs] + list(given.names(n).values()):
            if x not in out and (x.split('__')[0] in said or x.startswith('__') and any(c and c in x for c in said)) and T.spans(text, x):
                out.add(x)
    return sorted(out)


def static_place(path, text, source):
    """(name in this text, name of the place in the source file, its declaration) of a static function without a name in the game, or None."""
    import check_rules as R
    name, head = unit_file(path), re.match(r'(?:\s|/\*.*?\*/|//[^\n]*|#[^\n]*)*', text, re.S).group(0)
    code = R.blank(text)
    said = {d[0]: ' '.join(code[d[1]:d[2]].split()) for d in R.definitions(code)}
    if name not in said:
        return None
    for a in re.findall(r'\b(?:func_|0x)([0-9A-Fa-f]{2,8})\b', head):
        place = 'func_%08X' % int(a, 16)
        if place != name and re.search(r'^[ \t]*INCLUDE_ASM\s*\([^)\n]*\b%s\s*\)' % place, source, re.M):
            return name, place, said[name] + ';'
    return None


def compared(path, home, image, static=None):
    """{function: score} of a version of the source file `home`. static: what static_place() found"""
    ready, specs = None, []
    if static:
        ready = T.build(path, None, None, image, '')
        specs = ['%s@%s:0x%X' % (n, image, int(static[1][5:], 16)) for n in ready[1].funcs if n.split('__')[0] == static[0]]
    _, res, _, _ = T.evaluate(path, specs, image, every=True, home=home, ready=ready)
    return {r.name: 100.0 if r.match else min(r.score, 99.9) for r in res}


def unit_file(path):
    return os.path.splitext(os.path.basename(path))[0]


def one(root, path, compare, images_of, names, unit=None):
    """-> {function: score} of the functions in this version. Raises LookupError or cc.CompileError."""
    text, unit = read(os.path.join(root, path)), unit or os.path.dirname(path).split('process/parked/', 1)[-1]
    home = next((h for h in ('src/%s.cpp' % unit, 'src/%s.c' % unit, 'src/modules/%s.cpp' % unit) if os.path.exists(os.path.join(root, h))), None)
    if home:
        text = re.sub(r'^[ \t]*#[ \t]*include[ \t]*"[^"\n]*/%s"[^\n]*\n' % re.escape(home), '', text, flags=re.M)
    complete = re.search(r'^\s*#\s*include\b', text, re.M)
    if not home and complete and unit != unit_file(path):
        return one(root, path, compare, images_of, names, unit_file(path))
    if not home and complete:                               # the source file is not there yet: a module has it, or main
        home = 'src/modules/%s.cpp' % unit if images_of('src/modules/%s.cpp' % unit) else 'src/%s.cpp' % unit
    if not home:
        raise LookupError('no source file src/%s.cpp or src/modules/%s.cpp' % (unit, unit))
    static = static_place(path, text, read(os.path.join(root, home))) if home and not complete else None
    mine = [n for n in names(text) if not static or n.split('__')[0] != static[0]]
    if not mine and not static:
        raise LookupError('no function in it that the game has under this name')
    if not complete:
        whole, first = read(os.path.join(root, home)), True
        if static:                                          # its declaration and its uses get the name of the text
            name, place, declaration = static
            whole, first = T.substitute(whole, place, '@HERE@'), False
            whole = re.sub(r'^[ \t]*extern\s+"C"\s+[^;{}\n]*\b%s\b[^;{}]*;' % place, lambda m: declaration, whole, flags=re.M)
            whole = re.sub(r'\b%s\b' % place, name, whole)
        for n in mine:                                      # the text goes to the place of its first function, the others go away
            if first or T.spans(whole, n) or re.search(r'^[ \t]*INCLUDE_ASM\s*\([^)\n]*\b%s\s*\)' % re.escape(n), whole, re.M):
                whole, first = T.substitute(whole, n, '@HERE@' if first else ''), False
        text = whole.replace('@HERE@', text)
    out = os.path.join(root, 'build', 'retry_parked', path.split('process/parked/', 1)[-1])
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, 'w', encoding='utf-8') as f:
        f.write(text)
    got = compare(out, home, (images_of(home) or ['main'])[0], *([static] if static else []))
    got = {n: s for n, s in got.items() if n in mine or static and n.split('__')[0] == static[0]}
    if not got:
        raise LookupError('none of its functions was compared')
    return got


def retry(root, compare=compared, images_of=T.module_file, names=names_in, paths=()):
    """All versions, or these -> [Row]"""
    out = []
    for path in paths or versions(root):
        key = store.digest('best score of a version', path, read(os.path.join(root, path)))
        old = json.loads(store.get('parked', key) or b'{}')
        try:
            now, error = one(root, path, compare, images_of, names), ''
        except LookupError as e:
            now, error = {}, str(e)
        except T.cc.CompileError as e:
            rows = [x for x in str(e).split('\n') if re.match(r'\S+:\d+: (?!warning)', x)] or str(e).split('\n')
            now, error = {}, 'does not compile: ' + rows[0]
        except SystemExit as e:
            now, error = {}, str(e)
        better = [(n, old[n], s) for n, s in sorted(now.items()) if n in old and s > old[n] + 1e-9]
        new = [(n, s) for n, s in sorted(now.items()) if n not in old]
        if better or new:
            store.put('parked', key, json.dumps({**old, **{n: max(s, old.get(n, 0)) for n, s in now.items()}}, sort_keys=True).encode())
        out.append(Row(path, now, better, new, error))
    return out


def line(r):
    show = lambda s: 'MATCH' if s >= 100 else '%.1f%%' % s  # noqa: E731
    if r.error:
        return 'NO RESULT %s: %s' % (r.path, r.error)
    if r.better:
        return 'BETTER %s: %s' % (r.path, ', '.join('%s %s -> %s' % (n, show(a), show(b)) for n, a, b in r.better))
    return '%s %s: %s' % ('new' if r.new else 'as before', r.path, ', '.join('%s %s' % (n, show(s)) for n, s in sorted(r.scores.items())))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('paths', nargs='*')
    ap.add_argument('-v', action='store_true')
    a = ap.parse_args()
    with heavy.places(500, 'retry_parked.py'):
        rows = retry(ROOT, paths=a.paths)
    for r in sorted(rows, key=lambda r: not r.better):
        if r.better or r.new or r.error or a.v:
            print(line(r))
    print('retry_parked: %d versions, %d better, %d new, %d without a result' % (
        len(rows), sum(bool(r.better) for r in rows), sum(bool(r.new) for r in rows), sum(bool(r.error) for r in rows)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
