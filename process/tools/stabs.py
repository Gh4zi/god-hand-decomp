"""The types of a source file as the compiler itself describes them: it is run with -gstabs+ and its notes are read.

    db = load(text)      text = the assembly of cc1plus -gstabs+
    db.types {no: T}     db.structs {name: T}      db.enums {name: T}      db.vars {name: no}
    T: kind = int ptr ref arr struct enum func const void size ... ; struct: size, fields [(name, no, offset, bits)], bases [(offset, no)],
       methods {name: [M]}, statics {name: (no, physical name)};  M: name, args (mangled), ret (no), const, static, slot (of the virtual table or None), cls
"""
import re


class T:
    def __init__(self, kind, **k):
        self.kind, self.name, self.of = kind, '', None
        self.__dict__.update(k)


class M:
    pass


class DB:
    def __init__(self):
        self.types, self.structs, self.enums, self.vars = {}, {}, {}, {}
        self.s, self.i = '', 0

    def peek(self):
        return self.s[self.i:self.i + 1]

    def num(self):
        m = re.compile(r'-?\d+').match(self.s, self.i)
        self.i = m.end()
        return int(m.group())

    def until(self, c):
        j = self.s.index(c, self.i)
        r = self.s[self.i:j]
        self.i = j + 1
        return r

    def ref(self, name=''):
        """A type number, with its definition when one follows; the number."""
        n = self.num()
        if self.peek() == '=':
            self.i += 1
            self.types[n] = T('fwd')
            t = self.body(n, name)
            self.types[n].__dict__.update(t.__dict__)
        return n

    def alias(self, n):
        return T('same', of=n)

    def body(self, me, name):
        c = self.peek()
        if c.isdigit():
            n = self.ref()
            return T('void') if n == me else self.alias(n)
        self.i += 1
        if c == '@':                                    # an attribute: the size in bits
            a = self.until(';')
            t = self.body(me, name)
            return T('int', name=name, size=int(a[1:]) // 8, bool=True) if a[0] == 's' else t
        if c == '-':
            self.num()
            self.until(';')
            return T('int', name=name, size=1, bool=True)
        if c == 'r':
            self.ref()
            self.until(';')
            a = self.until(';')
            b = self.until(';')
            return T('int', name=name, lo=a, hi=b)
        if c in '*&':
            return T('ptr' if c == '*' else 'ref', of=self.ref())
        if c in 'kB':
            return T('same', of=self.ref(), const=c == 'k')
        if c == 'f':
            return T('func', of=self.ref())
        if c == 'a':
            self.i += 1
            self.ref()
            self.until(';')
            self.until(';')
            hi = self.until(';')
            return T('arr', n=int(hi) + 1 if re.match(r'-?\d+$', hi) else 0, of=self.ref())
        if c == 'x':
            k = self.peek()
            self.i += 1
            return T('struct' if k in 'su' else 'enum', name=self.name(':'), fwd=True)
        if c == 'e':
            v = []
            while self.peek() != ';':
                n = self.until(':')
                v.append((n, int(self.until(','))))
            self.i += 1
            t = T('enum', name=name, values=v)
            return t
        if c == '#':
            if self.peek() == '#':
                self.i += 1
                r = self.ref()
                self.until(';')
                return T('method', of=r)
            k = self.ref()
            self.i += 1
            r = self.ref()
            while self.peek() == ',':
                self.i += 1
                self.ref()
            self.until(';')
            return T('method', of=r, cls=k)
        if c in 'su':
            return self.struct(me, name, c)
        raise ValueError('stab type %r at %s' % (c, self.s[self.i - 20:self.i + 40]))

    def name(self, c):
        """up to the character c, `::` belongs to the name; also inside < >"""
        j, d = self.i, 0
        while True:
            x = self.s[j]
            if x == '<':
                d += 1
            elif x == '>':
                d -= 1
            elif x == c and not d:
                if c == ':' and self.s[j + 1:j + 2] == ':':
                    j += 2
                    continue
                break
            j += 1
        r = self.s[self.i:j]
        self.i = j + 1
        return r

    def struct(self, me, name, c):
        t = T('struct', name=name, union=c == 'u', size=self.num(), fields=[], bases=[], methods={}, statics={})
        if self.peek() == '!':
            self.i += 1
            n = self.num()
            self.i += 1
            for _ in range(n):
                self.i += 2                             # virtual, protection
                o = int(self.until(','))
                t.bases.append((o // 8, self.ref()))
                self.i += 1
        while self.peek() not in (';', ''):
            j = self.i
            while self.s[j] != ':':
                j += 1
            if self.s[j:j + 2] == '::':                 # the methods of one name
                n = self.s[self.i:j]
                self.i = j + 2
                self.methods(t, n)
                continue
            n = self.s[self.i:j]
            self.i = j + 1
            if n.startswith('$v') or n.startswith('_v'):
                pass
            if self.peek() == '/':
                self.i += 2
            r = self.ref()
            if n.startswith('$vf'):                     # $vf279: the class with the pointer to the table
                t.vptr = r, int(self.s[self.i + 1:self.s.index(';', self.i)]) // 8
                self.until(';')
                continue
            if n.startswith('$vb'):
                self.until(';')
                continue
            if self.peek() == ':':
                self.i += 1
                t.statics[n] = (r, self.until(';'))
                continue
            self.i += 1
            o = int(self.until(','))
            t.fields.append((n, r, o // 8, int(self.until(';'))))
        self.i += 1
        if self.peek() == '~':
            self.i += 1
            if self.peek() == '%':
                self.i += 1
                self.ref()
            self.i += self.peek() == ';'
        return t

    def methods(self, t, n):
        while self.peek() != ';':
            m = M()
            m.name, m.of, m.owner = n, self.ref(), t
            self.i += 1
            m.args = self.until(';')
            self.i += 1
            m.const = self.peek() in 'BD'
            self.i += 1
            k = self.peek()
            self.i += 1
            m.static, m.slot, m.cls = k == '?', None, None
            if k == '*':
                m.slot = self.num()
                self.i += 1
                m.cls = self.ref()
                self.i += 1
            t.methods.setdefault(n, []).append(m)
        self.i += 1

    # ---- questions
    def get(self, n):
        t = self.types.get(n)
        k = 0
        while t is not None and t.kind in ('same', 'fwd') and t.of is not None and k < 20:
            t, k = self.types.get(t.of), k + 1
        if t is not None and t.kind == 'struct' and getattr(t, 'fwd', False):
            return self.structs.get(t.name, t)
        return t

    def sizeof(self, n):
        t = self.get(n)
        if t is None:
            return 0
        if t.kind == 'arr':
            return t.n * self.sizeof(t.of)
        if t.kind in ('ptr', 'ref', 'enum'):
            return 4
        if t.kind == 'struct':
            return getattr(t, 'size', 0)
        return SIZES.get(t.name, getattr(t, 'size', 4))


SIZES = {'char': 1, 'signed char': 1, 'unsigned char': 1, 'short int': 2, 'short unsigned int': 2, 'int': 4, 'unsigned int': 4, 'long int': 8,
         'long unsigned int': 8, 'long long int': 8, 'long long unsigned int': 8, 'float': 4, 'double': 8, 'bool': 1, 'wchar_t': 2,
         '__int128_t': 16, '__uint128_t': 16, 'long double': 8}


def load(text):
    db, part = DB(), ''
    for m in re.finditer(r'^\s*\.stabs\s+"((?:[^"\\]|\\.)*)",(\d+),\d+,\d+,\S*$', text, re.M):
        s = m.group(1)
        if s.endswith('\\\\'):
            part += s[:-2]
            continue
        s, part = part + s, ''
        if m.group(2) not in ('128', '32', '38', '40', '36'):
            continue
        db.s, db.i = s, 0
        try:
            name = db.name(':')
        except IndexError:
            continue
        c = db.peek()
        try:
            if c in 'tT':
                db.i += 1 + (s[db.i + 1] == 't')
                n = db.ref(name)
                t = db.types.get(n)
                if t and t.kind == 'struct' and not getattr(t, 'fwd', False):
                    db.structs.setdefault(name, t)
                    t.no = n
                elif t and t.kind == 'enum' and not getattr(t, 'fwd', False):
                    db.enums.setdefault(name, t)
                    t.name = t.name or name
            elif c in 'GSV' or c.isdigit() or c == '-':
                db.i += c in 'GSV'
                db.vars.setdefault(name, db.ref())
        except (ValueError, IndexError, AttributeError) as e:
            db.bad = getattr(db, 'bad', []) + ['%s: %r at %s' % (name, e, s[max(0, db.i - 40):db.i + 40])]
    return db
