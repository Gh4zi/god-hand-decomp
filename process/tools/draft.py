#!/usr/bin/env python3
"""Drafts of the functions of any source file that are nearly the final text, compiled and compared.

    tools/dk.sh python3 process/tools/draft.py --unit cCamera           all open functions: scratch/draft/cCamera.cpp, a copy of src/cCamera.cpp
                                                                        with a draft in the place of each INCLUDE_ASM line
    tools/dk.sh python3 process/tools/draft.py --unit cCamera -f X -f Y only these (mangled name, plain name or address)
    tools/dk.sh python3 process/tools/draft.py --unit cEm32 --test      the finished functions drafted again, to measure this tool; the file is build/draft/cEm32.cpp
        --raw FUNC    what m2c wrote for one function      --image r206     a file of a module (src/modules/r206.cpp: --unit modules/r206)

Printed: a line for each function: MATCH, or the score and the class of the miss as tools/try.py gives them, or why it does not compile
(then the draft stands in the file under #if 0 above the INCLUDE_ASM line).
The names temp_.., var_.. and v10 are left for you to name; M2C_ERROR, unk.. and goto are what the script could not write.
"""
import argparse
import json
import multiprocessing
import os
import re
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', '..', 'tools')]
import cc  # noqa: E402
import draft_types as dt  # noqa: E402
import draft_text as dx  # noqa: E402
import headertext as ht  # noqa: E402
import image as im  # noqa: E402


def unit_functions(src, image):
    m = dt.named(image)
    if image == 'main':
        import progress
        r = progress.unit_range(src)
        return [f for f in m.funcs if r[0] <= f.addr < r[1]]
    names = open(src, encoding='utf8').read()
    return [f for f in m.funcs if f.name in names or f.how == 'sym']


def draft_one(job):
    i, text = job
    f = FS[i]
    import draft_m2c
    t = time.time()
    import signal

    def late(*_):
        raise TimeoutError('no end after 60 s')
    signal.signal(signal.SIGALRM, late)
    signal.alarm(60)
    try:
        raw, err = draft_m2c.decompile(K, f, text, CTX)
        body, why = dx.function(K, f, raw)
    except Exception as e:
        import traceback
        raw, body, why = '', None, repr(e) + traceback.format_exc()[-500:]
    signal.alarm(0)
    return f.name, raw, body, why, time.time() - t


def definitions(text):
    """The functions that the text defines: [(start, end, class, base, number of parameters)]"""
    out, at = [], 0
    for x in ht.split_items(text):
        i = text.index(x, at)
        at = i + len(x)
        s = ht.strip(x).strip()
        if not s.endswith('}') or '(' not in s or re.match(r'(?:class|struct|union|enum|typedef|namespace|extern "C"|template|static const|const|inline)\b', s) or re.match(r'[^({]*=', s):
            continue
        m = re.match(r'(.*?)(~?\w+|operator\s*\S+?)\s*\(', s, re.S)
        if not m:
            continue
        c = re.search(r'(\w+)::\s*$', m[1])
        f = ht.read_func(re.sub(r'\b\w+::(?=~?\w+\s*\(|operator)', '', s, count=1))
        lead = len(x) - len(x.lstrip())
        out.append((i + lead, at, c[1] if c else '', m[2], len(f.params) if f else -1))
    return out


def compile_all(path, image, blocks, head):
    """Compile; the functions with errors go. {name: error}"""
    bad = {}
    for _ in range(25):
        try:
            cc.compile(path, image=image)
            return bad
        except cc.CompileError as e:
            log = str(e)
        L = open(path, encoding='utf8').read().split('\n')
        where, name = {}, None
        for n, l in enumerate(L, 1):
            m = re.match(r'/\* DRAFT (\S+) \*/$', l)
            if m:
                name = m[1]
            elif l.startswith('/* END */'):
                name = None
            where[n] = name
        got = {}
        for f, n, msg in re.findall(r'(?m)^([^\s:]+):(\d+): (.*)$', log):
            w = where.get(int(n)) if os.path.basename(f) == os.path.basename(path) else None
            if w and w not in got and not msg.startswith(('warning', 'In ')):
                got[w] = msg
        if not got and 'exit -' in log:                       # the compiler itself ends: which function does it?
            live = [x for x in blocks if blocks[x]]
            lo, hi = 0, len(live)
            while lo < hi:
                mid = (lo + hi) // 2
                open(path, 'w', encoding='utf8', newline='\n').write(head({x: blocks[x] for x in live[:mid + 1]}))
                try:
                    cc.compile(path, image=image)
                    broken = False
                except cc.CompileError as e:
                    broken = 'exit -' in str(e)
                lo, hi = (lo, mid) if broken else (mid + 1, hi)
            if lo < len(live):
                got[live[lo]] = 'the compiler ends without a word'
        if not got:
            print('the file does not compile:\n' + log[:1500])
            return None
        bad.update(got)
        blocks.update({k: None for k in got})
        open(path, 'w', encoding='utf8', newline='\n').write(head(blocks))
    return bad


def main():
    global K, FS, CTX
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument('--unit', required=True)
    p.add_argument('-f', action='append', default=[])
    p.add_argument('--test', action='store_true')
    p.add_argument('--raw', action='store_true')
    p.add_argument('--image', default='')
    p.add_argument('--show', action='store_true', help='print the drafts too')
    p.add_argument('-j', type=int, default=4)
    a = p.parse_args()
    t0 = time.time()
    src = 'src/%s.cpp' % a.unit
    image = a.image or ('main' if '/' not in a.unit else os.path.basename(a.unit))
    if not os.path.exists(src):
        sys.exit('draft: no %s; begin it with tools/newunit.py' % src)
    text = open(src, encoding='utf8').read()
    FS = unit_functions(src, image)
    asm = set(re.findall(r'(?m)^INCLUDE_ASM\((\w[^)]*)\)', text))
    skip = re.compile(r'__tf\d|_GLOBAL_|__static_init')
    FS = [f for f in FS if (f.name in asm) != a.test and not skip.match(f.name)]
    if a.f:
        want = {(im.find(x) or type('', (), {'addr': None})).addr for x in a.f}
        FS = [f for f in FS if f.addr in want or f.name in a.f or f.name.split('__')[0] in a.f]
    if not FS:
        sys.exit('draft: nothing to do')
    K = dt.Known(src, image, FS)
    import draft_m2c
    texts = [draft_m2c.asm(K, f) for f in FS]
    CTX = K.context + ''.join(draft_m2c.stack_of(t, draft_m2c.am_name(f.name)) for t, f in zip(texts, FS))
    os.makedirs('build/draft', exist_ok=True)
    open('build/draft/context.c', 'w').write(CTX)
    res = {}
    with multiprocessing.get_context('fork').Pool(a.j) as pool:
        for n, raw, body, why, s in pool.imap_unordered(draft_one, sorted(enumerate(texts), key=lambda x: -len(x[1])), 1):
            res[n] = (raw, body, why)
    t1 = time.time()
    if a.raw:
        for n, r in res.items():
            print(r[0])
        return
    blocks = {n: r[1] for n, r in res.items()}
    known_inc = set(re.findall(r'(?m)^#include\s*"(.*?)"', text))
    more = ''.join('#include "%s"\n' % h for h in K.more if h not in known_inc)
    text = re.sub(r'(?m)^((?:#include.*\n)+)', lambda m: m[1] + more, text, count=1)
    if a.test:
        name = {}
        for f in FS:
            fn = K.fn[dt.cname(f.name)]
            name.setdefault((fn.cls.split('::')[-1], fn.base, len(fn.args) if fn.kind != 'dtor' else 0), f.name)
        parts, at = [], 0
        for s, e, c, b, k in definitions(text):
            n = name.get((c, b, k))
            if n:
                parts += [text[at:s], n]
                at = e
        parts.append(text[at:])
    else:
        parts, at = [], 0
        for m in re.finditer(r'(?m)^INCLUDE_ASM\((\w[^)]*)\);?', text):
            if m[1] in blocks:
                parts += [text[at:m.start()], m[1]]
                at = m.end()
        parts.append(text[at:])
    own = os.path.basename(a.unit)
    os.makedirs('build/draft', exist_ok=True)
    if os.path.exists('build/draft/%s.h' % own):
        os.remove('build/draft/%s.h' % own)
    if K.missing:                                           # a copy of the header beside the file: it is found first
        h = open('include/%s.h' % own, encoding='utf8').read()
        c = re.search(r'(?ms)^(?:class|struct) %s\b[^;{]*\{.*?(?=^\})' % own, h)
        if c:
            h = h[:c.end()] + 'public:\n    ' + '\n    '.join(K.missing) + '\n' + h[c.end():]
            open('build/draft/%s.h' % own, 'w', encoding='utf8', newline='\n').write(h)
    here = set(parts[1::2])
    old = dict(blocks)

    def head(b):
        s = ''
        for i, x in enumerate(parts):
            if i % 2 == 0:
                s += x
            elif b.get(x):
                s += '/* DRAFT %s */\n%s/* END */' % (x, b[x])
            else:
                s += '' if a.test else 'INCLUDE_ASM(%s);' % x
        return s
    path = 'build/draft/%s.cpp' % os.path.basename(a.unit)
    full = parts
    if not a.test:                                          # the finished functions are not needed to compile the others
        parts = list(parts)
        for i in range(0, len(parts), 2):
            x = parts[i]
            for s, e, *_ in reversed(definitions(x) if x.strip() else []):
                if not x[s:e].lstrip().startswith('static'):
                    x = x[:s] + x[e:]
            parts[i] = x
    open(path, 'w', encoding='utf8', newline='\n').write(head(blocks))
    bad = compile_all(path, image, blocks, head)
    if bad is None:
        return 1
    good = [n for n in here if blocks.get(n)]
    score = {}
    if good:
        r = subprocess.run([sys.executable, 'tools/try.py', path, '--image', image, '--json', '--no-log'] + [x for n in good for x in ('-f', n)],
                           stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, env=dict(os.environ, CAP='0'))
        try:
            data = json.loads(r.stdout[r.stdout.index('{') if r.stdout.lstrip()[:1] == '{' else r.stdout.index('['):])
            score = data
        except ValueError:
            print(r.stdout[:1500], r.stderr[:1500])
    open('build/draft/score.json', 'w').write(json.dumps(score))
    rows = {x['name']: x for x in score.get('functions', [])} if isinstance(score, dict) else {x.get('name'): x for x in score}
    n = [0, 0, 0, 0]
    size = {f.name: f.size for f in FS}
    for f in FS:
        x = f.name
        if x not in here:
            print('%-50s %5d  not in the text' % (x[:50], f.size))
        elif not old.get(x):
            print('%-50s %5d  no draft: %s' % (x[:50], f.size, res[x][2][:200]))
        elif x in bad:
            print('%-50s %5d  does not compile: %s' % (x[:50], f.size, bad[x][:150]))
        else:
            y = rows.get(x, {})
            ok = y.get('match')
            n[0] += bool(ok)
            n[1] += f.size if ok else 0
            print('%-50s %5d  %s' % (x[:50], f.size, 'MATCH' if ok else '%s %s' % (y.get('score'), y.get('class', y.get('wall', '')))))
        if a.show and old.get(x):
            print(old[x])
    if not a.test:                                          # what does not compile stands beside its INCLUDE_ASM line
        parts = full
        s = head(blocks)
        path = 'scratch/draft/%s.cpp' % os.path.basename(a.unit)
        os.makedirs('scratch/draft', exist_ok=True)
        if K.missing:
            print('taken for methods of %s, their declarations are missing in include/%s.h:\n    %s' % (own, own, '\n    '.join(K.missing)))
        for x, msg in bad.items():
            s = s.replace('INCLUDE_ASM(%s);' % x, '#if 0 /* %s */\n%s#endif\nINCLUDE_ASM(%s);' % (msg.replace('*/', '* /'), old[x], x))
        s = re.sub(r'(?m)^/\* (?:DRAFT \S+|END) \*/\n?', '', s)
        open(path, 'w', encoding='utf8', newline='\n').write(s)

    print('%d functions, %d compile, %d match (%d of %d bytes); %.0f s for the drafts, %.0f in all; %s' % (
        len(FS), len(good), n[0], n[1], sum(size.values()), t1 - t0, time.time() - t0, path))


if __name__ == '__main__':
    sys.exit(main())
