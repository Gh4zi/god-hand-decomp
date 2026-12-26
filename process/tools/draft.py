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
import multiprocessing.pool
import os
import re
import subprocess
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', '..', 'tools')]
import cc  # noqa: E402
import draft_fix  # noqa: E402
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


def crashes(path, image, text):
    """Does the compiler end without a message on this text?"""
    open(path, 'w', encoding='utf8', newline='\n').write(text)
    try:
        cc.compile(path, image=image)
        return False
    except cc.CompileError as e:
        return 'exit -' in str(e)
    finally:
        os.remove(path)


def compile_all(path, image, blocks, head):
    """Compile; what the compiler says about a function is put right (draft_fix.py) or the function goes.
    -> ({name: error}, the object); blocks gets the text that compiles"""
    bad, rounds = {}, {}
    for _ in range(60):
        try:
            return bad, cc.compile(path, image=image).obj
        except cc.CompileError as e:
            log = str(e)
        L = open(path, encoding='utf8').read().split('\n')
        where, name, first = {}, None, 0
        for n, l in enumerate(L, 1):
            m = re.match(r'/\* DRAFT (\S+) \*/$', l)
            if m:
                name, first = m[1], n + 1
            elif l.startswith('/* END */'):
                name = None
            where[n] = name, n - first
        got = {}
        for f, n, msg in re.findall(r'(?m)^([^\s:]+):(\d+): (.*)$', log):
            w, k = where.get(int(n), (None, 0)) if os.path.basename(f) == os.path.basename(path) else (None, 0)
            if w and not msg.startswith(('warning', 'confused by', 'In ', '(Each', 'for each')):
                got.setdefault(w, []).append((k, msg.strip()))
        if not got and 'exit -' in log:                       # the compiler itself ends: which function does it?
            live = [x for x in blocks if blocks[x]]
            groups = [live[i::8] for i in range(8) if live[i::8]]
            with multiprocessing.pool.ThreadPool(8) as pool:
                while groups:
                    ends = pool.map(lambda j: crashes('%s_%d.cpp' % (path[:-4], j[0]), image, head({x: blocks[x] for x in j[1]})), list(enumerate(groups)))
                    broken = [g for g, e in zip(groups, ends) if e]
                    for g in broken:
                        if len(g) == 1:
                            got[g[0]] = [(0, 'the compiler ends without a word')]
                    groups = [h for g in broken if len(g) > 1 for h in (g[::2], g[1::2])]
        if not got:
            print('the file does not compile:\n' + log[:1500])
            return None, None
        for w, errors in got.items():
            decls, rounds[w] = {}, rounds.get(w, 0) + 1
            text, good, changed = draft_fix.repair(blocks[w], errors, K, decls)
            new = [d for d in decls if d not in DECLS and d.split('(')[0] not in [x.split('(')[0] for x in DECLS]]
            if good and rounds[w] < 12 and (changed or new):
                blocks[w] = text
                DECLS.extend(new)
            else:
                k, bad[w] = draft_fix.STUCK or errors[0]
                if os.environ.get('DRAFT_WHY'):
                    print('%s: %s\n  %s' % (w, bad[w], (blocks[w].split('\n') + [''] * 99)[k]))
                LAST[w] = blocks[w]
                blocks[w] = None
        open(path, 'w', encoding='utf8', newline='\n').write(head(blocks))
    return bad, None


DECLS, LAST, DATA = [], {}, {}
FIELD = '#define FIELD(type, object, offset) (*(type *) ((char *) (object) + (offset)))     /* a place that the class has no member for yet */\n'


def signature(f, raw):
    """The types that m2c gave the parameters of a function; one that is only read as four numbers is a vector."""
    n = re.escape(dt.cname(f.name))
    m = re.search(r'(?m)^[^\n/=;]*\b%s\(([^;{]*)\) \{\n((?:.*\n)*?)\}' % n, raw)
    if not m:
        return []
    out = []
    for p in m[1].split(', '):
        q = re.match(r'(.*?)(\w+)$', p.strip())
        t = q[1].strip().replace('?', 's32') if q else 's32'
        if q and t in ('void *', 's32'):
            at = set(re.findall(r'\b%s->unk([0-9A-F]+)__(\w+)' % q[2], m[2]))
            of = re.findall(r'\(+(\w+) \*\) %s\)+->' % q[2], m[2])      # methods of a class are called for it
            if of and dt.ident(of[0]) in {dt.ident(x) for x in K.db.structs if x}:
                t = of[0] + ' *'
            elif len(at) > 1 and {x for x, _ in at} <= {'0', '4', '8', 'C'} and {y for _, y in at} <= {'f32', 'cVec'}:
                t = 'cVec *'
        out.append(t)
    fn = K.fn[dt.cname(f.name)]
    return out[1:] if fn.cls and not fn.static else out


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
    os.makedirs('build/draft', exist_ok=True)
    own = os.path.basename(a.unit)
    if os.path.exists('build/draft/%s.h' % own):
        os.remove('build/draft/%s.h' % own)
    if not os.path.exists('include/%s.h' % own):            # no header yet: what tools/headers.py knows of the class
        subprocess.run([sys.executable, 'tools/headers.py', '--out', 'build/draft', own], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        if os.path.exists('build/draft/%s.h' % own):
            h = open('build/draft/%s.h' % own, encoding='utf8').read()
            h = re.sub(r'\bMTX\b', 'cMatrix', re.sub(r'\bVEC\b', 'cVec', h))
            h = re.sub(r'(?m)^(#define \w+\n)', r'\1#include "vec.h"\n', h, count=1)
            open('build/draft/%s.h' % own, 'w', encoding='utf8', newline='\n').write(h)
    K = dt.Known(src, image, FS)
    import draft_m2c
    draft_m2c.KNOWN_ROWS = K.rows = {}
    K.objects = draft_m2c.OBJECTS
    texts = [draft_m2c.asm(K, f) for f in FS]

    def run(which):
        global CTX
        CTX = K.context + ''.join(draft_m2c.stack_of(t, draft_m2c.am_name(f.name)) for t, f in zip(texts, FS))
        open('build/draft/context.c', 'w').write(CTX)
        with multiprocessing.get_context('fork').Pool(a.j) as pool:
            for n, raw, body, why, s in pool.imap_unordered(draft_one, sorted(which, key=lambda x: -len(x[1])), 1):
                res[n] = (raw, body, why)
            pool.close()                                    # leaving the block ends the pool by force, which takes 5 seconds
            pool.join()
    res = {}
    vague = [(i, t) for i, t in enumerate(texts) if 'M2C_UNK' in K.fn[dt.cname(FS[i].name)].args]
    if vague:                                               # what their parameters are, m2c finds out; then everything with that
        for _ in range(2):                                  # twice: what one of them takes says what another one hands on
            before = {FS[i].name: list(K.fn[dt.cname(FS[i].name)].args) for i, _ in vague}
            run(vague)
            new = {FS[i].name: signature(FS[i], res[FS[i].name][0]) for i, _ in vague}
            if _ == 0:
                first = before
            else:
                for n, x in first.items():
                    K.fn[dt.cname(n)].args = list(x)
            K.learn(new)
    run(list(enumerate(texts)))
    t1 = time.time()
    if a.raw:
        for n, r in res.items():
            print(r[0])
        return
    blocks = {n: r[1] for n, r in res.items()}
    for r in res.values():                                  # what m2c takes the variables without a name for
        for ty, n in re.findall(r'(?m)^extern ([\w ?]+?[ *]+)(D_[0-9A-F]{8});', r[0]):
            if '*' in ty or n not in DATA:
                DATA[n] = ty.strip()
    draft_fix.DATA = DATA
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
    free, missing = K.outside()
    DECLS.extend(free)
    header = next((p for p in ('build/draft/%s.h' % own, 'include/%s.h' % own) if os.path.exists(p)), '')
    new_header = header.startswith('build')
    if missing and header:                                  # a copy of the header beside the file: it is found first
        h = open(header, encoding='utf8').read()
        c = re.search(r'(?ms)^(?:class|struct) %s\b[^;{]*\{.*?(?=^\})' % own, h)
        if c:
            h = h[:c.end()] + 'public:\n    ' + '\n    '.join(missing) + '\n' + h[c.end():]
            open('build/draft/%s.h' % own, 'w', encoding='utf8', newline='\n').write(h)
    here = set(parts[1::2])
    old = dict(blocks)

    # the type information comes with the class as soon as its functions are text
    parts = [re.sub(r'(?m)^INCLUDE_ASM\((?:__t[fi]\d|_GLOBAL_)[^)]*\);?\n', '', x) if i % 2 == 0 and not a.test else x for i, x in enumerate(parts)]

    def head(b):
        s = FIELD + 'DECLARATIONS'
        for i, x in enumerate(parts):
            if i % 2 == 0:
                s += x
            elif b.get(x):
                s += '/* DRAFT %s */\n%s/* END */' % (x, b[x])
            else:
                s += '' if a.test else 'INCLUDE_ASM(%s);' % x
        i = max([m.end() for m in re.finditer(r'(?m)^#include.*\n', s)] or [0])
        if '"bit.h"' not in s and re.search(r'\b(?:bitTest|flagTest|bitOn|bitOff|bitCk)\(', s):
            s = s[:i] + '#include "bit.h"\n' + s[i:]
            i += len('#include "bit.h"\n')
        s = s[:i] + ''.join(d + '\n' for d in DECLS) + s[i:]
        return s.replace('DECLARATIONS', '', 1)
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
    bad, obj = compile_all(path, image, blocks, head)
    if bad is None:
        return 1
    good = [n for n in here if blocks.get(n)]
    score = {}
    called = {}                                             # name in the object: our name; a method without a name of the game's is called otherwise there
    if good and obj:
        import progress
        have = progress.symbols(obj)
        at = {f.name: f.addr for f in FS}
        for n in good:
            q = n if n in have else next((h for h in sorted(have) if h.startswith(n + '__')), n)
            called[q] = n
        r = subprocess.run([sys.executable, 'tools/try.py', path, '--image', image, '--json', '--no-log'] + [
            x for q, n in called.items() for x in ('-f', q if q == n else '%s@%s:0x%x' % (q, image, at[n]))],
                           stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, env=dict(os.environ, CAP='0'))
        try:
            data = json.loads(r.stdout[r.stdout.index('{') if r.stdout.lstrip()[:1] == '{' else r.stdout.index('['):])
            score = data
        except ValueError:
            print(r.stdout[:1500], r.stderr[:1500])
    open('build/draft/score.json', 'w').write(json.dumps(score))
    rows = {called.get(x['name'], x['name']): x for x in (score.get('functions', []) if isinstance(score, dict) else score)}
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
            print(blocks.get(x) or LAST.get(x) or old[x])
    if not a.test:                                          # what does not compile stands beside its INCLUDE_ASM line
        parts = full
        s = head(blocks)
        path = 'scratch/draft/%s.cpp' % os.path.basename(a.unit)
        os.makedirs('scratch/draft', exist_ok=True)
        if new_header:
            print('there is no include/%s.h: the drafts use build/draft/%s.h, written by tools/headers.py' % (own, own))
        if missing:
            print('taken for methods of %s, their declarations are missing in include/%s.h:\n    %s' % (own, own, '\n    '.join(missing)))
        for x, msg in bad.items():
            s = s.replace('INCLUDE_ASM(%s);' % x, '#if 0 /* %s */\n%s#endif\nINCLUDE_ASM(%s);' % (msg.replace('*/', '* /'), LAST.get(x) or old[x], x))
        s = re.sub(r'(?m)^/\* (?:DRAFT \S+|END) \*/\n?', '', s)
        open(path, 'w', encoding='utf8', newline='\n').write(s)

    print('%d functions, %d compile, %d match (%d of %d bytes); %.0f s for the drafts, %.0f in all; %s' % (
        len(FS), len(good), n[0], n[1], sum(size.values()), t1 - t0, time.time() - t0, path))


if __name__ == '__main__':
    sys.exit(main())
