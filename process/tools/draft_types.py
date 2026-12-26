"""What draft.py knows of the names and types of one source file: its own headers and those of everything that its functions use.

    k = Known(src, image, funcs)       src may have no text yet
    k.context                          the declarations for m2c (C)          k.fn {name for m2c: Fn}   functions
    k.cxx(no) the C++ text of a type   k.accessor {global: function that returns it}
"""
import glob
import os
import re
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', '..', 'tools')]
import cc  # noqa: E402
import demangle as dm  # noqa: E402
import headertext as ht  # noqa: E402
import image as im  # noqa: E402
import stabs  # noqa: E402

PRIM = {'int': 's32', 'unsigned int': 'u32', 'char': 'char', 'signed char': 's8', 'unsigned char': 'u8', 'short int': 's16', 'short unsigned int': 'u16',
        'long int': 's64', 'long unsigned int': 'u64', 'long long int': 's64', 'long long unsigned int': 'u64', 'float': 'f32', 'double': 'f64', 'bool': 'bool',
        'wchar_t': 'u16', '__int128_t': 'u128', '__uint128_t': 'u128', 'long double': 'f64'}
HEAD = ''.join('typedef %s %s;\n' % x for x in (
    ('signed char', 's8'), ('unsigned char', 'u8'), ('short', 's16'), ('unsigned short', 'u16'), ('int', 's32'), ('unsigned int', 'u32'), ('unsigned char', 'bool'),
    ('long long', 's64'), ('unsigned long long', 'u64'), ('float', 'f32'), ('double', 'f64'), ('int', 'M2C_UNK'))) + 'typedef struct { u64 lo, hi; } u128;\n'


def ident(s):
    return re.sub(r'\W+', '_', s).strip('_')


def cname(s):
    return re.sub(r'[$.]', '_', s)


class Fn:
    """A function: cls, base, kind (func ctor dtor oper), static, args [C++ types], names of them, ret (C++ text), decl (it is declared), slot"""


def named(image, _memo={}):
    """The image with the names of tools/given.py in it, in this process only."""
    if image not in _memo:
        import bisect
        import given
        m = im.load(image)
        for a, n in given.names(image).items():
            f = m.func(a)
            if f:
                f.name = n
                m._fn[n] = f
            elif a in m._sa:
                m._sa[a].name = n
            else:
                m._sa[a] = im.Sym(n, a, 'given')
                bisect.insort(m._labels, a)
        _memo[image] = m
    return _memo[image]


class Known:
    def __init__(self, src, image, funcs, extra=''):
        self.src, self.img, self.funcs = src, named(image), funcs
        self.extra = extra
        self.used()
        self.headers()
        self.compile()
        self.declared()
        self.functions()
        self.write()

    def used(self):
        """The names that the functions call and the variables they read."""
        self.callees, self.globals = {}, {}
        img = self.img
        for f in self.funcs:
            for a in range(f.addr, f.addr + f.size, 4):
                r = img.reloc_at.get(a)
                if not r:
                    continue
                t = r[1]
                if isinstance(t, int):
                    g = img.func(t)
                    if g and g.addr == t:
                        self.callees[g.name] = g
                    elif not g:
                        self.globals.setdefault(re.sub(r"\+0x\w+$", "", img.label(t)), t)
                elif t not in self.callees:
                    g = None if t in self.globals else im.find(t)
                    if g:
                        self.callees[t] = g
                    else:
                        self.globals[t] = None
            self.callees[f.name] = f

    def headers(self):
        """The text to compile: the includes of the source file, and those that the names need."""
        text = open(self.src, encoding='utf8').read() if os.path.exists(self.src) else ''
        self.text = text
        self.includes = re.findall(r'(?m)^#include\s*([<"].*?[>"])', text)
        own = '"%s.h"' % os.path.basename(self.src)[:-4]
        first = []                                          # its own header, when the text does not have it yet
        if own not in self.includes and (os.path.exists('include/' + own[1:-1]) or os.path.exists('build/draft/' + own[1:-1])):
            first = [own[1:-1]]
        where = {}
        for h in glob.glob('include/*.h'):
            t = open(h, encoding='utf8').read()
            for c in re.findall(r'(?m)^(?:class|struct)\s+(\w+)\s*(?::[^{;]*)?\{', t):
                where.setdefault(('c', c), os.path.basename(h))
            t = re.sub(r'(?s)/\*.*?\*/', '', t)
            for c in re.findall(r'(?m)^(?:extern\s+|inline\s+)?[\w: ]+[\s*&]+(\w+)\s*(?:\(|\[|;)', t):
                where.setdefault(('n', c), os.path.basename(h))
        need = []
        for n in list(self.callees) + list(self.globals):
            p = dm.parse(n)
            keys = [('c', p.cls)] if p and p.cls else [('n', p.base if p else n)]
            for a in (p.args or [] if p else []):
                keys += [('c', x) for x in re.findall(r'\b([a-zA-Z_]\w+)\b', a)]
            need += [where[k] for k in keys if k in where]
        self.more = [h for h in dict.fromkeys(first + need) if '"%s"' % h not in self.includes]

    def run(self, text):
        prof = cc.settings(self.src, None, None, 'main' if self.img.name == 'main' else self.img.name, '')
        pid, p, fl = prof
        step = next(s for s in p['steps'] if s['name'] == 'cc1plus')
        with tempfile.TemporaryDirectory(prefix='types') as d:
            a, b = os.path.join(d, 'a.ii'), os.path.join(d, 'a.s')
            open(a, 'w', encoding='latin-1', errors='replace').write(text)
            fl = dict(fl, cflags=[x for x in fl['cflags'] if not x.startswith(('-g', '-O'))] + ['-O0', '-gstabs+'])
            log = cc.run_step(step, p, fl, a, b, **({'check': False} if 'check' in cc.run_step.__code__.co_varnames else {}))
            return (open(b, encoding='latin-1').read() if os.path.exists(b) else ''), log

    def pre(self, incs):
        p = os.path.join('build', 'draft', 'draft_%d.cpp' % os.getpid())      # beside a header that draft.py wrote
        open(p, 'w').write(''.join('#include %s\n' % i for i in ['"types.h"'] + incs))
        try:
            return cc.compile(p, image=self.img.name, only_pre=True).pre.replace('#pragma interface "', '#pragma x "')
        finally:
            os.remove(p)

    def compile(self):
        inc = self.includes + ['"%s"' % h for h in self.more]
        own = re.sub(r'(?m)^#.*$', '', self.text)
        own = '\n'.join(x for x in ht.split_items(own) if re.match(r'\s*(?:/\*.*?\*/\s*)*(?:extern\b|(?:struct|class|union|enum)\b[^()]*\{|typedef|[^(){}=]*\([^{}]*\)\s*;)', x, re.S) and 'INCLUDE_ASM' not in x)
        self.own = own
        skip, own_first = set(), bool(self.more) and self.more[0] == os.path.basename(self.src)[:-4] + '.h'
        for _ in range(24):
            text = self.pre(inc) + '\n' + own + '\n'
            names = [g for g in self.globals if g not in skip and re.fullmatch(r'\w+', g) and re.search(r'\b%s\b' % g, text) and not dm.parse(g)]
            first = text.count('\n') + 1
            text += ''.join('__typeof__(%s) *probe__%s;\n' % (g, g) for g in names)
            self.pretext = text
            try:
                out, log = self.run(text)
                break
            except cc.CompileError as e:
                log = str(e)
            bad = [int(x) for x in re.findall(r'(?m)^[^\s:]*:(\d+):', log)]
            b = [names[i - first] for i in bad if first <= i < first + len(names)]
            if b:
                skip.update(b)
                continue
            if own and any(i > text.count('\n', 0, text.find(own)) for i in bad):
                own = ''
                continue
            if self.more:
                self.more.pop(0 if own_first and _ > 8 else -1)
                own_first = own_first and _ <= 8
                inc = self.includes + ['"%s"' % h for h in self.more]
                continue
            raise SystemExit('draft: the headers of %s do not compile: %s' % (self.src, log[:600]))
        else:
            raise SystemExit('draft: the headers of %s do not compile: %s' % (self.src, log[:600]))
        self.db = stabs.load(out)
        self.accessor = {}
        for r, n, g in re.findall(r'(?m)^\s*inline\s+([\w: ]+[*&]+)\s*(\w+)\(\)\s*\{\s*return\s+(\w+);\s*\}', self.pretext):
            self.accessor[g] = n

    def declared(self):
        """The declarations as the text has them: (class or '', name) -> [Func]"""
        self.decls = {}

        def add(cls, items):
            for x in items:
                s = ht.strip(x).strip()
                m = re.match(r'extern\s+"C"\s*\{', s)
                if m:
                    add(cls, ht.split_items(s[m.end():s.rindex('}')]))
                    continue
                m = re.match(r'(?:class|struct)\s+(\w+)\s*(?::[^{;]*)?\{', s)
                if m:
                    c = ht.read_class(x)
                    if c:
                        for f in c.funcs:
                            self.decls.setdefault((c.name, f.base), []).append(f)
                        continue
                if '(' in s and not s.startswith(('typedef', 'template', '#')):
                    f = ht.read_func(x)
                    if f:
                        self.decls.setdefault((cls, f.base), []).append(f)
        add('', ht.split_items(self.pretext))

    def functions(self):
        self.fn = {}
        for n, g in self.callees.items():
            self.fn[cname(n)] = self.function(n, g)

    def function(self, n, g=None):
        import abi
        f, p = Fn(), dm.parse(n)
        f.mangled, f.cls, f.base, f.kind, f.static, f.const = n, '', n, 'func', False, False
        f.args, f.names, f.ret, f.decl, f.slot, f.g = [], [], None, False, None, g
        if p and p.kind in ('func', 'ctor', 'dtor', 'oper', 'static', 'conv'):
            f.cls, f.base, f.kind, f.args = p.cls or '', p.base, p.kind, list(p.args or [])
            f.const = bool(getattr(p, 'const', False))
        ds = self.decls.get((f.cls, f.base)) or self.decls.get((f.cls.split('::')[-1], f.base)) or []
        if p is None and ds:                                 # a name of C
            f.args = [t for t, _ in ds[0].params]
        same = [d for d in ds if len(d.params) == len(f.args)]
        key = [re.sub(r'\W', '', dm_norm(a)) for a in f.args]
        d = next((d for d in same if [re.sub(r'\W', '', dm_norm(t)) for t, _ in d.params] == key), same[0] if same else None)
        if d:
            f.decl, f.names, f.ret, f.static = True, [x for _, x in d.params], d.ret, d.static
            if p is None:
                f.args = [t for t, _ in d.params]
        if f.cls and not d and f.kind == 'func' and g:
            f.static = bool(abi.is_static(p))
        if not d and g and p is None:
            t = abi.takes(self.img, g)
            f.args = ['M2C_UNK'] * (t.ints if t.fixed is None else t.fixed) + ['f32'] * t.floats + ['...'] * (t.fixed is not None)
            own = os.path.basename(self.src)[:-4]
            if g in self.funcs and t.ints and n.startswith('func_') and own in self.db.structs:   # most likely a method of the class of the file
                f.cls, f.args, f.member = own, f.args[1:], True
                f.names = ['arg%d' % (i + 1) for i in range(len(f.args))]
        if f.ret is None and f.kind == 'func' and g:
            f.ret = {'int': 's32', 'float': 'f32', 'void': 'void', 'maybe': 'void'}[abi.settled(im.load(g.image), g)[0]]
        if f.kind == 'ctor':
            f.ret = f.cls + ' *'
        if f.kind == 'dtor':
            f.ret, f.args = 'void', ['int']
        f.ret = f.ret or 's32'
        return f

    def learn(self, types):
        """{name: [types]} of the parameters that m2c found for functions that nobody declares; then the declarations again"""
        for n, a in types.items():
            f = self.fn[cname(n)]
            f.args = [new if old == 'M2C_UNK' else old for old, new in zip(f.args, a + f.args[len(a):])]
        self.write()

    def outside(self):
        """C++ declarations: (of the functions that have no name yet, as C has them; of the missing methods of the class of the file)"""
        free, own = [], []
        for f in self.fn.values():
            if f.decl or f.base in ('main',):
                continue
            mine = f.cls == os.path.basename(self.src)[:-4] and f.g in self.funcs
            if mine and f.kind in ('ctor', 'dtor'):
                own.append('%s%s(%s);' % ('virtual ~' if f.kind == 'dtor' else '', f.cls, ', '.join(f.args) if f.kind == 'ctor' else ''))
            if f.kind != 'func':
                continue
            a = ['%s %s' % (re.sub(r'^void \*$', 'u8 *', x.replace('M2C_UNK', 's32')), f.names[i] if i < len(f.names) else '') if x != '...' else x for i, x in enumerate(f.args)]
            if mine or getattr(f, 'member', False):
                own.append('%s%s %s(%s)%s;' % ('static ' if f.static else '', f.ret, f.base, ', '.join(a), ' const' if f.const else ''))
            elif not f.cls and f.g in self.funcs and dm.parse(f.mangled) is not None and not re.search(r'\b%s\s*\(' % re.escape(f.base), self.pretext):
                free.append('%s %s(%s);' % (f.ret, f.base, ', '.join(a)))
            elif not f.cls and dm.parse(f.mangled) is None and not re.search(r'\b%s\s*\(' % re.escape(f.base), self.pretext):
                known = f.g in self.funcs or 'f32' in f.args
                free.append('extern "C" %s %s(%s);' % (f.ret, f.base, (', '.join(a) or 'void') if known else '...'))
        return free, own

    # ---- types as C for m2c
    def c(self, no, name=''):
        """C declaration of a variable of type no."""
        t = self.db.get(no)
        if t is None or t.kind in ('void', 'method', 'func', 'fwd', 'same'):
            return ('void ' + name).strip() if t is not None and t.kind == 'void' or not name.startswith('*') else ('void ' + name).strip()
        if t.kind in ('ptr', 'ref'):
            u = self.db.get(t.of)
            if u and u.kind in ('func', 'method'):
                return 'void *' + name
            return self.c(t.of, '(*%s)' % name if u and u.kind == 'arr' else '*' + name)
        if t.kind == 'arr':
            return self.c(t.of, '%s[%d]' % (name, t.n))
        if t.kind == 'struct':
            self.want.add(t.name)
            return ('%s %s' % (ident(t.name) or 's32', name)).strip()
        if t.kind == 'enum':
            if t.name and t.name in self.db.enums and self.sane(t.name):
                self.wantenum.add(t.name)
                return ('enum %s %s' % (ident(t.name), name)).strip()
            return ('s32 ' + name).strip()
        return ('%s %s' % (PRIM.get(t.name, 's32'), name)).strip()

    def sane(self, n):
        return len(self.db.enums[n].values) < 900

    def ctext(self, t, name=''):
        """The same from the text of a C++ type; (declaration, by reference)"""
        t = re.sub(r'\b(const|volatile|struct|class|enum|register)\b', ' ', t).strip()
        if t in ('...', 'M2C_UNK'):
            return (t + ' ' + name if name and t != '...' else t), False
        ref = '&' in t
        m = re.match(r'([\w:<>, ]+?)\s*((?:[*&]|\s)*)((?:\(.*)?(?:\[.*)?)$', t)
        if not m:
            return ('void *' + name if '*' in t or '&' in t else 's32 ' + name), ref
        b, p, arr = m.group(1).strip(), re.sub(r'\s|&', '', m.group(2)) + ('*' if ref and '(' not in t else ''), m.group(3)
        words = {'unsigned int': 'u32', 'unsigned char': 'u8', 'unsigned short': 'u16', 'signed char': 's8', 'int': 's32', 'short': 's16', 'char': 'char', 'float': 'f32',
                 'long': 's64', 'unsigned long': 'u64', 'long long': 's64', 'unsigned long long': 'u64', 'double': 'f64', 'unsigned': 'u32', '__int128': 'u128', 'MTX_ROWS': 'f32'}
        b = words.get(b, b)
        if b == 'MTX_ROWS' or t == 'MTX_ROWS':
            return 'f32 (*%s)[4]' % name, False
        if b == 'f32' and '(' in arr:                       # f32 (*)[4], f32 (&)[4]
            n = re.search(r'\[(\d+)\]', arr)
            return 'f32 (*%s)[%s]' % (name, n.group(1) if n else '4'), ref
        if arr:
            p += '*'
        last = b.split('::')[-1]
        if b in ('s8', 'u8', 's16', 'u16', 's32', 'u32', 's64', 'u64', 'f32', 'f64', 'bool', 'void', 'char', 'u128'):
            return '%s %s%s' % (b, p, name), ref
        for k in (b, last):
            if k in self.db.structs:
                self.want.add(k)
                return '%s %s%s' % (ident(k), p, name), ref
            if k in self.db.enums and self.sane(k):
                self.wantenum.add(k)
                return 'enum %s %s%s' % (ident(k), p, name), ref
        n = next((no for no, x in self.typedefs.items() if x == last), None)
        if n is not None:
            return self.c(n, p + name), ref
        if p:
            self.opaque.add(ident(b))
            return '%s %s%s' % (ident(b), p, name), ref
        return 's32 ' + name, ref

    def fields(self, t, at=0, seen=None):
        """[(name, C declaration, offset, size)] with those of the classes below it"""
        seen = set() if seen is None else seen
        out = []
        for o, b in t.bases:
            b = self.db.get(b)
            if b is not None and b.kind == 'struct':
                out += self.fields(b, at + o, seen)
        if hasattr(t, 'vptr'):
            out.append(('vtbl', None, at + t.vptr[1], 4))
        for n, no, o, bits in t.fields:
            u = self.db.get(no)
            if not n:
                if u and u.kind == 'struct':
                    out += self.fields(u, at + o, seen)
                continue
            size = self.db.sizeof(no)
            if not size or bits != 8 * size:                 # a bit field: the whole of its type would move what is behind it
                continue
            n = ident(n)
            out.append((n, self.c(no, n), at + o, size, t.name))
            if t.union:
                break
        return out

    def alone(self, rows):
        """In the order of their places; a member that one of the same name hides is Class__Q__name."""
        last = {r[0]: i for i, r in enumerate(rows)}
        out = [r[:4] if last[r[0]] == i or r[1] is None else
               ('%s__Q__%s' % (r[4], r[0]), re.sub(r'\b%s\b' % r[0], '%s__Q__%s' % (r[4], r[0]), r[1])) + r[2:4] for i, r in enumerate(rows)]
        return sorted(out, key=lambda x: x[2])

    def slots(self, t):
        """{slot: M} of its virtual table"""
        d = {}
        for _, b in t.bases:
            b = self.db.get(b)
            if b is not None and b.kind == 'struct':
                d.update(self.slots(b))
        for ms in t.methods.values():
            for m in ms:
                if m.slot is not None and m.slot >= 0:
                    d[m.slot] = m
        return d

    def write(self):
        self.want, self.wantenum, self.opaque, self.typedefs = set(), set(), set(), {}
        for n, t in self.db.types.items():
            if t.name and t.kind not in ('struct', 'enum') and t.name not in PRIM:
                self.typedefs.setdefault(n, t.name)
        protos, self.vfn = [], {}
        for n, f in self.fn.items():
            a = []
            if f.cls and not f.static:
                self.ctext(f.cls + ' *')
                a.append(self.ctext(f.cls + ' *', 'this')[0])
            f.refs = []
            f.hidden = self.byaddress(f.ret) if f.kind != 'ctor' else ''
            if f.hidden:                                     # its result goes to an address that the caller gives in $a0
                self.ctext(f.hidden + ' *')
                a.insert(0, self.ctext(f.hidden + ' *', 'result')[0])
            for i, x in enumerate(f.args):
                nm = f.names[i] if i < len(f.names) and f.names[i] else ''
                if f.g in self.funcs and not nm and x != '...':
                    nm = 'arg%d' % (i + 1)
                    f.names = f.names + [''] * (i + 1 - len(f.names))
                    f.names[i] = nm
                copied = bool(self.byaddress(x))             # by value: the caller makes a copy and gives its address
                c, r = self.ctext(x + '&' if copied else x, nm if f.g in self.funcs else '')
                a.append(c)
                f.refs.append(r)
            r, f.retref = self.ctext(f.ret) if not f.hidden else ('void', False)
            protos.append('%s%s(%s);' % (r + ' ' if r[-1] not in '*' else r, n, ', '.join(a) or 'void'))
        for g in list(self.globals):
            no = self.db.vars.get('probe__' + g)
            if no is not None:
                protos.append('extern %s;' % self.c(self.db.get(no).of, g))
        body, done, vts = {}, [], {}
        while True:                                          # the classes, those inside of others first
            new = [n for n in self.want if n not in body]
            if not new:
                break
            for n in new:
                t = self.db.structs.get(n)
                if t is None or not n:
                    body[n] = None
                    continue
                body[n] = self.alone(self.fields(t))
                vts[n] = []
                if any(r[1] is None for r in body[n]):
                    self.vt(ident(n), t, vts[n])
        out = []

        def emit(n):
            if n in done or body.get(n) is None:
                return
            done.append(n)
            t, at, k, s = self.db.structs[n], 0, 0, []
            for name, decl, o, size in body[n]:
                m = re.match(r'(\w+) \w+(?:\[\d+\])*$', decl or '')
                if m:
                    q = next((x for x in body if ident(x) == m.group(1)), None)
                    if q and q != n:
                        emit(q)
                if o < at:
                    continue
                if o > at:
                    s.append('u8 pad%X[%d];' % (at, o - at))
                if decl is None:
                    s.append('struct %s_vt *vtbl;' % ident(n))
                    out.extend(vts[n])
                else:
                    s.append(decl + ';')
                at = o + size
            if t.size > at:
                s.append('u8 pad%X[%d];' % (at, t.size - at))
            out.append('struct %s {\n    %s\n};' % (ident(n), '\n    '.join(s) or 'u8 pad0[1];'))
        for n in sorted(body):
            emit(n)
        enums = ''.join('enum %s { %s };\n' % (ident(n), ', '.join('%s = %d' % (a, v if v < 1 << 31 else v - (1 << 32)) for a, v in self.db.enums[n].values)) for n in sorted(self.wantenum))
        self.opaque |= {ident(n) for n in body if n and body[n] is None}
        self.bodies = body
        self.context = HEAD + enums + ''.join('typedef struct %s %s;\n' % (ident(n), ident(n)) for n in sorted(self.opaque | {ident(x) for x in body if x}) if n) + \
            '\n'.join(out) + '\n' + '\n'.join(protos) + '\n'

    def vt(self, n, t, out):
        d, s = self.slots(t), []
        for i in range(max(d or [0]) + 1):
            s.append('s16 d%d; s16 i%d;' % (i, i))
            m = d.get(i)
            if not m:
                s.append('void *f%d;' % i)
                continue
            p = dm.parse('x__1A' + m.args) if m.args and not m.args.startswith('_$_') else None
            a = list(p.args or []) if p and m.args and not m.args.startswith('_$_') else []
            if m.args.startswith('_$_'):
                a = ['int']
            q = [self.ctext(x + '&' if self.byaddress(x) else x) for x in a]
            r = self.c(self.db.types[m.of].of) if self.db.types[m.of].of is not None else 'void'
            h = self.byaddress(r)
            s.append('%s(*v%d_%s)(%svoid *%s);' % ('void ' if h else r + ' ' if r[-1] != '*' else r, i, 'dtor' if m.args.startswith('_$_') else ident(m.name), h and h + ' *, ', ''.join(', ' + x[0] for x in q)))
            f = Fn()
            f.mangled, f.cls, f.base, f.kind, f.static, f.args, f.refs, f.ret, f.retref = '', '', m.name, 'virt', False, a, [x[1] for x in q], r, self.isref(m)
            f.hidden = h
            if m.args.startswith('_$_'):
                f.kind = 'vdtor'
            self.vfn['v%d_%s' % (i, 'dtor' if m.args.startswith('_$_') else ident(m.name))] = f
        out.append('struct %s_vt { %s };' % (n, ' '.join(s)))

    def byaddress(self, t):
        """The class, when a value of this type is given by its address: it has a copy constructor or a destructor."""
        t = re.sub(r'\b(const|struct|class)\b', '', t or '').strip()
        s = self.db.structs.get(t)
        if s is None or not re.fullmatch(r'\w+', t):
            return ''
        for b in [s] + [self.db.get(x) for _, x in s.bases]:
            for ms in (b.methods.values() if b is not None and b.kind == 'struct' else ()):
                for m in ms:
                    if m.args.startswith('_$_') or m.args.startswith('_%d%s' % (len(t), t)) or re.match(r'(?:__\d+\w+?)?RC%d%s$' % (len(t), t), m.args) and m.name in (t, '__ct', '__base_ctor'):
                        return t
        return ''

    def isref(self, m):
        t = self.db.get(self.db.types[m.of].of) if self.db.types[m.of].of is not None else None
        return bool(t and t.kind == 'ref')


def dm_norm(t):
    t = ht.norm(re.sub(r'\bunsigned int\b', 'u32', re.sub(r'\bunsigned char\b', 'u8', re.sub(r'\bunsigned short\b', 'u16', re.sub(r'\bshort\b', 's16', re.sub(r'\bsigned char\b', 's8', t))))))
    return t.replace('float', 'f32').replace('const', '')
