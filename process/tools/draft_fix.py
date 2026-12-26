"""Drafts that do not compile: what the compiler says about a line, put right by a cast or a declaration. draft.py uses it.

    text, good, changed = repair(text, [(line, message)], known, decls)      the text of one function; line: 0 is its first
"""
import re

DATA = {}                    # {variable without a name: what m2c takes it for}
TYPE = r"`((?:[^'`]|'(?!\s|$))*)'"


def split_args(s):
    """The arguments of a call whose text begins behind its '(' -> [(start, end)]"""
    out, d, at = [], 0, 0
    for i, c in enumerate(s):
        if c in '([{':
            d += 1
        elif c in ')]}':
            if not d:
                out.append((at, i))
                return out
            d -= 1
        elif c == ',' and not d:
            out.append((at, i))
            at = i + 1
    return []


def local(text, name):
    """The type that a local of the function is declared with, or ''"""
    m = re.search(r'(?m)^    ([\w ]+?[ *]+)%s;' % re.escape(name), text)
    return m[1].strip() if m else ''


def declare(L, line):
    k = next((i for i, l in enumerate(L) if l.endswith('{')), 0) + 1
    if line not in L:
        L.insert(k, line)
        if k + 1 < len(L) and L[k + 1].strip() and not re.match(r'    [\w ]+[ *]+\w+(?:\[\d+\])*;$', L[k + 1]):
            L.insert(k + 1, '')
        return True
    return False


def paren(e):
    return e if re.fullmatch(r'[\w.\->]+(?:\([^()]*\))?|\d\S*', e) else '(%s)' % e


def cast(line, ty):
    """The value of the statement gets a cast."""
    m = re.match(r'(\s*(?:return|[^=;]*?[^=!<>&|+*/^-] ?=(?!=)) *)(.*);$', line)
    if not m or m[2].startswith('(%s) ' % ty) or not m[2]:
        return line
    e = re.sub(r'^\((?:[\w ]+[ *]*)\) (?=[\w(*&])', '', m[2]) if m[2].startswith('(') and '*' in m[2].split(')')[0] else m[2]
    return '%s(%s) %s;' % (m[1], ty, paren(e))


def one(L, n, msg, known, decls):
    l = L[n]
    text = '\n'.join(L)
    m = re.match(r"(?:assignment to|initialization to|conversion to) %s from %s" % (TYPE, TYPE), msg) or re.match(r"(?:invalid )?conversion from (?P<b>`.*?') to (?P<a>`.*?')", msg)
    if m:
        ty = m['a'].strip("`'") if 'a' in m.groupdict() else m[1]
        v = re.match(r'\s*(\w+) = ', l)
        if 'discards' in msg and v and local(text, v[1]).endswith('*') and '(*' not in ty:    # a pointer that nobody writes through
            t = local(text, v[1])
            for i, x in enumerate(L):
                if re.match(r'    %s\s?%s;$' % (re.escape(t), v[1]), x):
                    L[i] = '    const %s%s;' % (t, v[1])
                    return True
        if v and ty.startswith('enum ') and re.match(r'\s*\w+ = [\w.\->]+\(.*\);$', l) and 'from `int' in msg:     # the function gives a number
            for i, x in enumerate(L):
                if re.match(r'    %s %s;$' % (re.escape(ty), v[1]), x):
                    L[i] = '    int %s;' % v[1]
                    return True
        if '(' not in ty:
            L[n] = cast(l, ty)
            if L[n] != l:
                return True
            k = re.search(r'\b(\w+)\(', l)
            return False if not k else False
        return False
    if 'forbids implicit conversion from `void *\' in assignment' in msg or 'forbids implicit conversion from `void *\' in initialization' in msg:
        v = re.match(r'\s*(?:([\w ]+?[ *]+))?(\w+) = ', l)
        ty = (v[1] or local(text, v[2])).strip() if v else ''
        f = re.match(r'\s*FIELD\(([^,]*), ', l)
        ty = ty or (f[1] if f else '')
        if not ty:
            q = re.match(r'\s*([^=]*?) = ', l)
            ty = '__typeof__(%s)' % q[1] if q else ''
        L[n] = cast(l, ty) if ty else l
        return L[n] != l
    m = re.match(r"return to %s from" % TYPE, msg)
    if m:
        L[n] = cast(l, m[1])
        return L[n] != l
    m = re.match(r"passing .*? (?:as|to) argument (\d+) of `(.*)'(?: discards| lacks| from|$|,)?", msg) or re.match(r"(?:conversion|passing) .* (?:in passing|as) argument (\d+) of `(.*)'", msg)
    if m:
        p = re.search(r'(\w+|operator\S+)\((.*)\)(?: const)?$', m[2])
        if not p:
            return False
        want = [p[2][a:b].strip() for a, b in split_args(p[2] + ')')]
        k = int(m[1]) - 1
        if not 0 <= k < len(want):
            return False
        t = re.sub(r'\s*=.*', '', want[k])
        for c in re.finditer(r'\b%s\(' % re.escape(p[1]), l):
            a = split_args(l[c.end():])
            if len(a) > k:
                s, e = a[k][0] + c.end(), a[k][1] + c.end()
                x = l[s:e].strip()
                if x.startswith('(%s) ' % t) or '(*)' in t:
                    continue
                if t.endswith('&'):
                    new = '*(%s *) &%s' % (t[:-1].strip(), paren(x)) if not x.startswith('*') else '*(%s *) %s' % (t[:-1].strip(), paren(x[1:]))
                else:
                    x = re.sub(r'^\([\w ]+\*+\) (?=[\w(&*])', '', x)
                    new = '(%s) %s' % (t, paren(x) if not x.startswith('&') else x)
                L[n] = l[:s] + (' ' if s and l[s - 1] == ',' else '') + new + l[e:]
                return L[n] != l
        return False
    m = re.match(r"`(\w+)' undeclared", msg)
    if m:
        v = m[1]
        g = known.fn.get(v)
        if g is not None and not g.cls:
            decls['extern "C" %s %s(...);' % (g.ret, v)] = 1
            return True
        if re.match(r'D_[0-9A-F]{8}$', v):
            size = 'f32' if re.search(r'(?:[-+*/] |= )%s\b' % v, l) and 'f32' in l else 's32'
            whole = not re.search(r'&%s\b' % v, text) or re.search(r'(?<!&)\b%s\b(?!\[)' % v, text)
            if '*' in DATA.get(v, ''):
                decls['extern "C" %s%s;' % ('u8 *' if DATA[v] in ('void *', '? *') else DATA[v].replace('?', 's32').rstrip('*') + '*' * DATA[v].count('*'), v)] = 1
                return True
            decls['extern "C" %s %s%s;' % (size, v, '' if whole else '[]')] = 1
            if not whole:
                for i, x in enumerate(L):
                    L[i] = re.sub(r'&%s\b' % v, v, x)
            return True
        if v == 'sp':
            return False
        if re.match(r'(?:temp|saved_reg|var|sp|phi)_?\w*$', v):
            return declare(L, '    %s %s;' % ('f32' if re.search(r'_f\d+', v) else 's32', v))
        return False
    m = re.match(r"implicit declaration of function `int (\w+)\(\.\.\.\)'", msg)
    if m:
        g = known.fn.get(m[1])
        decls['extern "C" %s %s(...);' % (g.ret if g else 's32', m[1])] = 1
        return True
    if re.match(r"(?:comparison|pointer/integer type mismatch|cast to pointer|ANSI C\+\+ forbids comparison)", msg):
        m = re.search(r'(==|!=|<=|>=|(?<!-)[<>](?![<>=])) ([\w.\->]+(?:\([^()]*\))?)', l)
        if m and not l[m.end():m.end() + 1] == '(':
            q = re.search(r"between .*? `([^']*\*)'", msg)
            ty = q[1] if q else 's32'
            a = re.search(r'([\w.\->]+(?:\([^()]*\))?) $', l[:m.start()])
            if 'integer' in msg and a:
                L[n] = l[:a.start()] + '(s32) ' + a[1] + ' ' + m[1] + ' (s32) ' + m[2] + l[m.end():]
            else:
                L[n] = l[:m.start()] + '%s (%s) %s' % (m[1], ty, m[2]) + l[m.end():]
            return True
        return False
    m = re.match(r"(?:base operand of `->'|request for member `\w+' in `\*?(\w+)')", msg)
    if m:
        for v in re.findall(r'\b(\w+)->', l):                # a number that is used as a pointer
            if local(text, v) in ('s32', 'int', 'u32', 'void *'):
                q = re.search(r'\b%s->(\w+)\(' % v, l)
                c = next((f.cls for f in known.fn.values() if q and f.base == q[1] and f.cls), '')
                if c:
                    L[n] = re.sub(r'\b%s->' % v, '((%s *) %s)->' % (c, v), l)
                    return True
        return False
    if re.match(r"aggregate value used where a float|`class cVec' used where a floating|no match for `(?:const )?cVec|incompatible types in assignment of `(?:cVec|float|int|f32|s32)'|no matching function for call to `cVec::cVec \((?:cVec|f32|float)", msg):
        x = re.sub(r'(?<![&\w.>])(v[0-9A-F]+)\b(?!\.|\[|->| \*?\w+;|\()', r'\1.x', l)       # its first number, which m2c writes like the vector
        L[n] = x
        return x != l
    if 'using pointer of type `void *\' in arithmetic' in msg or 'using pointer of type `const void *\' in arithmetic' in msg:
        x = re.sub(r'^(\s*)(\w+) ([-+])= (.*);$', r'\1\2 = (u8 *) \2 \3 \4;', l)
        if x == l:
            for v in re.findall(r'(?<![\w.>])(\w+) [-+] ', l):
                if re.search(r'\bvoid \*%s\b' % v, text):
                    x = re.sub(r'(?<![\w.>)] )(?<![\w.>])%s (?=[-+] )' % v, '(u8 *) %s ' % v, l, count=1)
                    break
            else:
                x = re.sub(r'(?<!\) )(FIELD\(void \*, [^()]*\)|\b\w+\[\d+\]) (?=[-+] )', r'(u8 *) \1 ', l, count=1)
        L[n] = x
        return x != l
    if msg.startswith('invalid use of array with unspecified bounds'):
        L[n] = re.sub(r'&(D_[0-9A-F]{8})\b', r'(u8 *) \1', l)
        return L[n] != l
    m = re.match(r"invalid operands `(.*?)' and `(.*?)' to binary `operator (&|\||<<|>>|%|\^|\*)'", msg)
    if m and '*' in m[1] + m[2]:
        q = re.search(r'\((\([^()]*\)|\w+) %s ' % re.escape(m[3]), l)
        if q and '*' in m[1]:
            L[n] = l[:q.start() + 1] + '(u32) ' + l[q.start() + 1:]
            return True
        return False
    m = re.match(r"cannot convert `.*' from type `.*' to type `(.*)'", msg)
    if m and '(' not in m[1]:
        L[n] = cast(l, m[1])
        return L[n] != l
    return False


STUCK = None                 # (line, message) of the first error that the last repair() had no answer to


def repair(text, errors, known, decls):
    """errors of one function -> (text, was every one of them answered?)"""
    global STUCK
    STUCK = None
    L = text.split('\n')
    todo, before = sorted(set(errors), reverse=True), list(L)
    good = 0
    seen = set()
    for n, msg in todo:
        if n in seen or n >= len(L):                         # one change of a line at a time: the others may be gone by then
            good += 1
            continue
        k = len(L)
        size = len(decls)
        if one(L, n, msg, known, decls):
            good += 1
            seen.add(n)
            if len(L) != k:                                  # the lines have moved: the rest in the next round
                good = len(todo)
                break
        elif len(decls) != size:
            good += 1
        else:
            STUCK = STUCK or (n, msg)
    return '\n'.join(L), good == len(todo) and bool(todo), L != before
