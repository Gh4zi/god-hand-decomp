"""Shapes of the source that m2c writes out as single statements: loops of labels and goto, vectors, flags, inline functions of the headers.
draft_text.py uses it.

    t = loops(t)   t = vectors(t)   t = flags(t)   t = Inlines(known).fold(t, cls)
"""
import re

import headertext as ht


def ind(l):
    return len(l) - len(l.lstrip(' '))


def top(s, words):
    """Does an operator of `words` stand outside of all brackets?"""
    d = 0
    for i, c in enumerate(s):
        d += (c in '([') - (c in ')]')
        if not d and any(s.startswith(w, i) for w in words):
            return True
    return False


def whole(s):
    """( ... ) that is one pair of brackets"""
    d = 0
    for i, c in enumerate(s):
        d += (c == '(') - (c == ')')
        if not d:
            return i == len(s) - 1 and s[:1] == '('
    return False


def negate(c):
    c = c.strip()
    if c.startswith('!') and (whole(c[1:]) or re.fullmatch(r'![\w.\->]+(?:\([^()]*\))?', c)):
        return c[2:-1] if whole(c[1:]) else c[1:]
    if not top(c, (' && ', ' || ')):
        m = re.match(r'(.*) (==|!=|<=|>=|<|>) (.*)$', c)
        if m and not top(m[1], (' == ', ' != ', ' < ', ' > ')) and m[1].count('(') == m[1].count(')'):
            if m[2] in ('==', '!=') or not re.search(r'\d\.|f$|\bfabs|\bx\b|\by\b|\bz\b', c):
                return '%s %s %s' % (m[1], {'==': '!=', '!=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}[m[2]], m[3])
        elif re.fullmatch(r'[\w.\->]+(?:\([^()]*\))?', c):
            return '!' + c
    return '!(%s)' % c


def inner(L, i, j, k):
    """Is line k, between i and j, inside of a loop or a switch that begins behind i?  -> 'loop', 'switch', ''"""
    d, got = ind(L[k]), ''
    for x in range(k - 1, i, -1):
        if L[x].strip() and ind(L[x]) < d and not re.match(r'\w+:$', L[x].strip()):
            d = ind(L[x])
            if re.match(r'\s*(?:do|while|for)\b', L[x]):
                return 'loop'
            if re.match(r'\s*switch\b', L[x]):
                got = 'switch'
    return got


LABEL = re.compile(r'\w+:$')


def names(t):
    """The name of an object for objbaseArray.SearchOM() is packed into a number by a loop of an inline function."""
    for _ in range(9):
        m = re.search(r'(?m)^ *if \(\*(\w+) != 0\) \{\n(?:(?! *\}).*\n){0,3}?loop_\d+:\n(?:(?!loop_).*\n){1,12}? *goto loop_\d+;\n(?: *\}\n)+', t)
        if not m or ' < 8' not in m[0]:
            break
        q = [x for x in re.finditer(r'(?m)^ *%s = ("[^"\n]*"|\w+);$' % m[1], t[:m.start()])]
        text = q[-1][1] if q else m[1]
        if re.fullmatch(r'\w+', text):
            q = [x for x in re.finditer(r'(?m)^ *%s = ("[^"\n]*");$' % text, t[:m.start()])]
            text = q[-1][1] if q else text
        k = re.compile(r'SearchOM\((\w+)\)').search(t, m.end())
        if not k:
            break
        t = t[:m.start()] + t[m.end():k.start(1)] + text + t[k.end(1):]
        t = re.sub(r'(?m)^ *%s = 0;\n' % k[1], '', t, count=1)
    return t


def globals_(t, accessors):
    """A pointer that an inline function gives, or a flag tested by a loop, stands in no local of the source."""
    for m in list(re.finditer(r'(?m)^ *(temp_\w+) = (\w+\(\)|"[^"\n]*");\n', t)):
        if m[2][0] != '"' and m[2][:-2] not in accessors or len(re.findall(r'(?m)^ *%s = ' % m[1], t)) != 1:
            continue
        t = re.sub(r'(?<![\w.>])%s\b' % m[1], lambda _: m[2], t.replace(m[0], '', 1))
    for m in list(re.finditer(r'(?m)^ *(temp_\w+) = (Sys\.[\w.\[\]]+);\n(?=loop_\d+:\n)', t)):
        if len(re.findall(r'(?<![\w.>])%s\b' % m[1], t)) == 2:
            t = re.sub(r'(?<![\w.>])%s\b' % m[1], lambda _: m[2], t.replace(m[0], '', 1))
    return t


def ramps(t):
    """v = a + k; do { S; if (v >= b) break; v += k } : the compiler has turned while (v < b) { v += k; S } round"""
    return re.sub(r'(?m)^( *)(\w+) = (\S+) ([-+]) (\S+);\n((?:\1\S.*\n)*?)\1while \(1\) \{\n((?:\1    .*\n)*?)\1    if \(!\((\2 [<>]=? \S+)\)\) \{\n\1        break;\n\1    \}\n\1    \2 \4= \5;\n\1\}$',
                  r'\1\2 = \3;\n\6\1while (\8) {\n\1    \2 \4= \5;\n\7\1}', t)


def small(t):
    """Locals that only the compiler has: a constant for the next line, a choice of the same value, a value that nobody reads."""
    # a mask that two copies of a joined end share
    for m in list(re.finditer(r'(?m)^( *)(var_\w+) = (0x\w+|\d+);\n( *.*\b\2\b.*)\n', t)):
        v = m[2]
        L = t.split('\n')
        at = [i for i, l in enumerate(L) if re.search(r'(?<![\w.>])%s\b' % v, l) and not re.match(r' {4}[\w ]+[ *]+%s;$' % v, l)]
        if all(re.match(r' *%s = (?:0x\w+|\d+);$' % v, L[i]) or i and re.match(r' *%s = (?:0x\w+|\d+);$' % v, L[i - 1]) and not re.match(r' *%s = ' % v, L[i]) for i in at):
            t = t.replace(m[0], re.sub(r'(?<![\w.>])%s\b' % v, m[3], m[4]) + '\n')
    t = re.sub(r'\b(0x[0-9A-F]{8}) \| 0xFFFF\b', lambda m: '0x%08X' % (int(m[1], 0) | 0xFFFF), t)
    t = re.sub(r'(?m)^( *)(\w+) = \((.*)\) \? \(\2 ([-+|&]) ([^()]*)\) : \2;$', lambda m: '%sif (%s) {\n%s    %s %s= %s;\n%s}' % (m[1], m[3], m[1], m[2], m[4], m[5], m[1]), t)
    t = re.sub(r'(?m)^( *)(\w+) = \((.*)\) \? ([^():]*) : \2;$', lambda m: '%sif (%s) {\n%s    %s = %s;\n%s}' % (m[1], m[3], m[1], m[2], m[4], m[1]), t)
    # p = q; q++; p->f();
    t = re.sub(r'(?m)^( *)(temp_\w+) = (var_\w+);\n( *\3 \+= \w+;\n)( *.*(?<![\w.>])\2->.*\n)', lambda m: re.sub(r'(?<![\w.>])%s->' % m[2], m[3] + '->', m[5]) + m[4]
               if len(re.findall(r'(?<![\w.>])%s\b' % m[2], t)) == 2 else m[0], t)
    # n = x + 1; x = n; if (n > ..)
    t = re.sub(r'(?m)^( *)(temp_\w+) = (.+) \+ 1;\n *(.+) = \2;\n( *if \()\2 ', lambda m: '%s++%s ' % (m[5], m[3] if not m[3].startswith('*') else '(%s)' % m[3])
               if m[3] == m[4] and len(re.findall(r'(?<![\w.>])%s\b' % m[2], t)) == 3 else m[0], t)
    for v in set(re.findall(r'(?m)^ *((?:var|temp)_\w+) = ', t)):
        n = len(re.findall(r'(?<![\w.>])%s\b' % v, t))
        d = re.findall(r'(?m)^ *%s = (?:[^();]|\(const s8 \*\)|"[^"\n]*"|\("[^"\n]*"\))*;\n' % v, t)
        if n == len(d):
            t = re.sub(r'(?m)^ *%s = .*;\n' % v, '', t)
    # the last switch of a function: return and break are the same
    m = re.search(r'(?ms)^( *)switch \([^\n]*\{\n((?:(?!\n\1\}).)*)\n\1\}\n(?: *\}\n)*\s*\Z', t)
    if m and not re.search(r'(?m)^ *(?:for|while|do|switch)\b.*\n', m[2]):
        t = t[:m.start(2)] + re.sub(r'(?m)^( *)return;$', r'\1break;', m[2]) + t[m.end(2):]
    return t


def rows(t):
    """for (i = 0; ..; i++) { p->x; p++; } with p = &a[0] in front of it : a[i].x"""
    L = t.split('\n')
    k = 0
    while k < len(L):
        m = re.match(r'( *)for \((\w+) = 0; .*; \2\+\+\) \{$', L[k])
        if not m:
            k += 1
            continue
        pad, e = m[1], next((x for x in range(k + 1, len(L)) if L[x] == m[1] + '}'), None)
        done = False
        for a in range(k - 1, max(-1, k - 9), -1) if e else ():
            if ind(L[a]) != len(pad) or not re.match(r' *[\w.\->\[\]]+ (?:[-+*/|&]|<<|>>)?= .*;$', L[a]):
                break
            q = re.match(r' *(var_\w+) = (&?)((?:[\w.\[\]]|->)+);$', L[a])
            if not q:
                continue
            v = re.compile(r'(?<![\w.>])%s\b' % q[1])
            step = [x for x in range(k + 1, e) if re.match(r' {%d}%s\+\+;$' % (len(pad) + 4, q[1]), L[x])]
            use = [x for x, l in enumerate(L) if v.search(l) and x != a and x not in step and not re.match(r' {4}[\w ]+[ *]+%s;$' % q[1], l)]
            if len(step) != 1 or any(not k < x < step[0] for x in use) or any(v.search(L[x]) for x in range(a + 1, k + 1)):
                continue
            if any(re.search(r'(?<![\w.>])%s(?!->|\w)' % q[1], L[x]) for x in use) or q[2] and not q[3].endswith('[0]') and not re.match(r'[vmo][0-9A-F]+$', q[3]):
                continue
            o = q[3][:-3] if q[3].endswith('[0]') else q[3]
            for x in use:
                L[x] = re.sub(r'(?<![\w.>])%s->' % q[1], lambda _: '%s[%s].' % (o, m[2]), L[x])
            del L[step[0]]
            del L[a]
            done = True
            break
        if not done:
            k += 1
    return '\n'.join(L)


def loops(t):
    L = t.split('\n')
    n = 0
    while n < len(L):
        m = re.match(r' *(loop_\d+):$', L[n])
        if not m or not one_loop(L, n, m[1]):
            n += 1
        else:
            n = 0
    return '\n'.join(L)


def one_loop(L, n, lab):
    jump = 'goto %s;' % lab
    first = next((k for k in range(n + 1, len(L)) if L[k].strip() and not re.match(r'\w+:$', L[k].strip())), None)
    if first is None:
        return False
    d = ind(L[first])
    end = next((k for k in range(first, len(L)) if L[k].strip() and ind(L[k]) < d and not re.match(r'(?:block|loop)_\d+:$', L[k].strip())), len(L))
    uses = [k for k, l in enumerate(L) if l.strip() == jump]
    if not uses or uses[0] < n or uses[-1] >= end:
        return False
    e = uses[-1]
    pad = ' ' * d
    inside = {l.strip()[:-1] for l in L[n:e] if re.match(r' *block_\d+:$', l)}
    late = [l.strip()[5:-1] for l in L[e + 1:end] if re.match(r' *goto block_\d+;$', l)]
    if len([x for x in late if x in inside]) > 1:            # the loop goes on behind this line: draft_text.jumps() copies the ends first
        return False
    deeper = lambda lines: ['    ' + x if x.strip() and not re.match(r'(?:block|loop)_\d+:$', x) else x for x in lines]
    if ind(L[e]) == d:                                       # S; goto loop;
        body, cond = L[n + 1:e], None
    else:
        while e < end and not (ind(L[e]) == d and L[e].strip() == '}'):
            e += 1
        if e >= end:
            return False
        a = next((k for k in range(e - 1, n, -1) if ind(L[k]) == d and L[k].strip()), None)      # the line that opens this block
        c = re.match(r' *if \((.*)\) \{$', L[a]) if a is not None else None
        if not c or L[e - 1].strip() != jump or ind(L[e - 1]) != d + 4:
            return False
        if a == first:
            lb = re.match(r'(block_\d+):$', L[a + 1].strip())
            if lb and e + 3 < len(L) and L[e + 2].strip() == 'goto %s;' % lb[1] and L[e + 3] == pad + '}' and sum(l.strip() == 'goto %s;' % lb[1] for l in L) == 1:
                q = re.match(r' *if \((.*)\) \{$', L[e + 1])
                if q:                                        # while (A || B)
                    L[n:e + 4] = ['%swhile (%s || %s) {' % (pad, group(c[1]), group(q[1]))] + continued(L, n, e - 1, L[a + 2:e - 1], jump) + [pad + '}']
                    return True
            if n + 1 == first or True:
                between = L[n + 1:first]
                L[n:e + 1] = between + ['%swhile (%s) {' % (pad, c[1])] + continued(L, n, e - 1, L[a + 1:e - 1], jump) + [pad + '}']
                return True
        body, cond = L[n + 1:a], c[1]
        tail = [x if LABEL.match(x) else x[4:] for x in L[a + 1:e - 1]]
        if tail:
            body = body + ['%sif (%s) {' % (pad, negate(cond)), pad + '    break;', pad + '}'] + tail
            cond = None
        elif any(x.strip() == jump for x in body):
            return False
    after = [re.match(r'(block_\d+):$', L[k].strip()) for k in range(e + 1, min(e + 3, len(L)))]
    out = {x[1] for x in after[:1] if x}
    k = e + 1
    while k < len(L) and (L[k].strip() == '}' or re.match(r'block_\d+:$', L[k].strip())):      # the end of the blocks around it leads there too
        x = re.match(r'(block_\d+):$', L[k].strip())
        if x:
            out.add(x[1])
        k += 1
    if cond is None and len(body) > 2 and body[-1] == pad + '}' and re.match(r' *goto (block_\d+);$', body[-2]) and body[-2].split()[1][:-1] in out:
        c = re.match(r'%sif \((.*)\) \{$' % pad, body[-3])
        if c and not any(x.strip() == jump for x in body[:-3]):
            body, cond = body[:-3], negate(c[1])
    new = ['%sdo {' % pad if cond else '%swhile (1) {' % pad] + body + ['%s} while (%s);' % (pad, cond) if cond else pad + '}']
    for k, l in enumerate(new):
        x = l.strip()
        if x == jump:
            if inner(new, 0, len(new), k) == 'loop':
                return False
            new[k] = l.replace(jump, 'continue;')
        elif re.match(r'goto (block_\d+);$', x) and x[5:-1] in out and not inner(new, 0, len(new), k):
            new[k] = l.replace(x, 'break;')
    L[n:e + 1] = [new[0]] + deeper(new[1:-1]) + [new[-1]]
    return True


def continued(L, i, j, body, jump):
    return [x.replace(jump, 'continue;') if x.strip() == jump else x for x in body]


def group(c):
    return '(%s)' % c if top(c, (' && ', ' || ')) else c


# ---------------------------------------------------------------- vectors
NUM = re.compile(r'( *)(\S+?)(->|\.)([xyzw]) = (.*);$')


def vectors(t):
    """v.x = a; v.y = b; v.z = c; v.w = 1.0f in any order, with other plain statements between: v = cVec(a, b, c)"""
    L = t.split('\n')
    i = 0
    while i < len(L):
        m = NUM.match(L[i])
        if m and gather(L, i, m):
            continue
        i += 1
    t = '\n'.join(L)
    # two vectors compared
    for _ in range(4):
        m = re.search(r'(?m)^( *)if \((\S+)(->|\.)x != (\S+?)(->|\.)x \|\| \2\3y != \4\5y \|\| \2\3z != \4\5z \|\| \((\w+) = 1, \(\2\3w != \4\5w\)\)\) \{\n *\6 = 0;\n *\}\n', t)
        if not m:
            break
        s = '%s%s = %s%s == %s%s;\n' % (m[1], m[6], '*' * (m[3] == '->'), m[2], '*' * (m[5] == '->'), m[4])
        rest = t[m.end():]
        q = re.match(r'( *)if \(\(%s \^ 1\) (==|!=) 0\) \{' % m[6], rest)
        if q:
            s, rest = '%sif (%s%s %s %s%s) {' % (q[1], '*' * (m[3] == '->'), m[2], '==' if q[2] == '==' else '!=', '*' * (m[5] == '->'), m[4]), rest[q.end():]
        t = t[:m.start()] + s + rest
    return t


def gather(L, i, m):
    v, sep, d = m[2], m[3], m[1]
    got, at, others = {m[4]: m[5]}, [i], []
    word = re.compile(r'(?<![\w.>])%s(?![\w])' % re.escape(v))
    for k in range(i + 1, min(i + 12, len(L))):
        q = NUM.match(L[k])
        if q and q[1] == d and (q[2], q[3]) == (v, sep) and q[4] not in got:
            got[q[4]] = q[5]
            at.append(k)
            if len(got) == 4:
                break
            continue
        o = re.match(r' *([\w.\->\[\]]+) (?:[-+*/|&]|<<|>>)?= (.*);$', L[k])
        if not o or ind(L[k]) != len(d) or word.search(L[k]) or re.search(r'\b(?!fabsf|sinf|cosf|sqrtf)\w+\(', o[2]):
            break
        others.append((k, o[1]))
    if not {'x', 'y', 'z'} <= set(got) or any(word.search(e) for e in got.values()):
        return False
    last = at[-1] if len(got) == 4 else max(at[:3])
    others = [(k, o) for k, o in others if k < last]
    star = '*' if sep == '->' else ''
    if got.get('w') == '1.0f':
        s = '%s%s%s = cVec(%s, %s, %s);' % (d, star, v, got['x'], got['y'], got['z'])
    else:
        x = [re.match(r'(\S+?)(->|\.)%s$' % c, got[c]) for c in 'xyz']
        if not all(x) or len({(y[1], y[2]) for y in x}) != 1 or 'w' in got or others and not re.match(r'v[0-9A-F]+$', x[0][1]):
            return False
        s = '%s%s%s = %s%s;' % (d, star, v, '*' if x[0][2] == '->' else '', x[0][1])
        at = [k for k in at if NUM.match(L[k])[4] != 'w']
    early = not any(re.search(r'(?<![\w.>])%s\b' % re.escape(o), e) for _, o in others for e in got.values())
    if not early and any('->' in o for _, o in others):
        return False
    place = at[0] if early else at[-1]
    keep = [(k, L[k]) for k in range(i, last + 1) if k not in at] + [(place - 0.5 if early else place, s)]
    L[i:last + 1] = [x for _, x in sorted(keep)]
    return True


# ---------------------------------------------------------------- flags
def one_bit(n):
    n &= 0xFFFFFFFF
    return n.bit_length() - 1 if n and not n & n - 1 else None


def flags(t):
    """The bits of the words of Sys are set, cleared and asked for by functions that take the word (bit.h)."""
    t = re.sub(r'\(s32\) ((?:[\w.\[\]]|->)*[fF]lag\w*(?:\[\d+\])?) (>=|<) 0\b', lambda m: ('!(%s & 0x80000000)' if m[2] == '>=' else '(%s & 0x80000000)') % m[1], t)
    t = re.sub(r'\bif \(\(([^()]* & 0x80000000)\)\)', r'if (\1)', t)
    W = r'(Sys\.m_(?:StopFlag|Flag)\w*)(?:\[(\d+)\])?'

    def no(m, k):
        return '%s, %d' % (m[2], 32 * int(m[3] or 0) + k)

    def on(m):
        k = one_bit(int(m[4], 0))
        return m[0] if k is None else '%sbitOn(%s);' % (m[1], no(m, k))
    t = re.sub(r'(?m)^( *)%s \|= (0x\w+|\d+);$' % W, on, t)

    def off(m):
        ks = [one_bit(~int(x, 0)) for x in re.findall(r'0x\w+|\d+', m[4])]
        return m[0] if None in ks else '\n'.join('%sbitOff(%s);' % (m[1], no(m, k)) for k in ks)
    t = re.sub(r'(?m)^( *)%s &= (0x\w+)U?;$' % W, off, t)
    t = re.sub(r'(?m)^( *)%s &= ~(0x\w+|\d+);$' % W, lambda m: m[0] if one_bit(int(m[4], 0)) is None else '%sbitOff(%s);' % (m[1], no(m, one_bit(int(m[4], 0)))), t)
    t = re.sub(r'(?m)^( *)(Sys\.m_(?:StopFlag|Flag)\w*)(?:\[(\d+)\])? = \2(?:\[\3\])?((?: & 0x\w+U?)+);$', off, t)

    def on_more(m):
        ks = [one_bit(int(x, 0)) for x in re.findall(r'0x\w+|\d+', m[4])]
        return m[0] if None in ks else '\n'.join('%sbitOn(%s);' % (m[1], no(m, k)) for k in ks)
    t = re.sub(r'(?m)^( *)(Sys\.m_(?:StopFlag|Flag)\w*)(?:\[(\d+)\])? = \2(?:\[\3\])?((?: \| (?:0x\w+|\d+)U?)+);$', on_more, t)
    t = re.sub(r'(?<=\()()(Sys\.m_(?:StopFlag|Flag)\w*)\[(\d+)\] & (0x\w+|\d+)(?=\))', lambda m: m[0] if one_bit(int(m[4], 0)) is None else 'bitCk(%s)' % no(m, one_bit(int(m[4], 0))), t)
    t = re.sub(r'!\((bitCk\([^()]*\))\)', r'!\1', t)
    P = r'((?:[\w.\[\]]|->)+(?:\([^()]*\))?)'
    t = re.sub(r'\(\(+\(u64\) %s >> (0x\w+|\d+)\) & 1\)' % P, lambda m: '(' * (m[0].count('(') - m[0].count(')')) + 'flagTest(%s, %d)' % (m[1], int(m[2], 0)), t)
    t = re.sub(r'\(+\(s64\) %s >> (0x\w+|\d+)\) & 1\)' % P, lambda m: '(' * (m[0].count('(') - m[0].count(')')) + 'bitTest(%s, %d)' % (m[1], int(m[2], 0)), t)
    t = re.sub(r'\(((?:[\w.\[\]]|->)+(?:\([^()]*\))?) \^ (\d+|0x\w+)\) (!=|==) 0', r'\1 \3 \2', t)
    return t


# ---------------------------------------------------------------- inline functions of the headers
class Inlines:
    """One line functions of the classes, { m_Task.m_pTask->sleep(frames); }: their statement in a text becomes the call."""

    def __init__(self, known):
        self.known, self.rules = known, {}
        self.read(known.pretext)

    def read(self, text):
        for x in ht.split_items(text):
            m = re.match(r'\s*(?:class|struct)\s+(\w+)[^{;]*\{', x)
            if not m:
                continue
            c = m[1]
            t = self.known.db.structs.get(c)
            if t is None:
                continue
            for q in re.finditer(r'(?m)^\s*(?:inline )?([\w ]+?[ *&]+)(\w+)\(([^()]*)\)\s*(?:const )?\{ (return )?([^{};]*); \}', x[m.end():]):
                self.rule(c, t, q[2], q[3], bool(q[4]), q[5], q[1])

    def members(self, t, seen=None):
        out = {n for n, *_ in t.fields} | set(t.methods)
        for _, b in t.bases:
            b = self.known.db.get(b)
            if b is not None and b.kind == 'struct':
                out |= self.members(b)
        return out

    def rule(self, c, t, name, params, back, body, ret):
        if not ('->' in body or re.search(r'\w\.\w+\(', body)) or 'this' in body or len(body) < 12:
            return
        ps = [re.search(r'(\w+)\s*$', p.split('=')[0]) for p in params.split(',') if p.strip()]
        ps = [p[1] for p in ps if p]
        if any(len(re.findall(r'\b%s\b' % p, body)) != 1 for p in ps):
            return
        mem = self.members(t)
        out, at, first, used = '', 0, True, []
        for w in re.finditer(r'(?<![\w.>])[A-Za-z_]\w*|(?:->|\.)\w+', body):
            out += re.escape(body[at:w.start()])
            at = w.end()
            if w[0] in ps:
                used.append(w[0])
                out += r'(?P<%s>[^(),]*(?:\([^()]*\))?[^(),]*)' % w[0]
            elif w[0] in mem:
                out += ('(?P<OBJ>%s)' if first else '(?P=OBJ)%s') % (r'(?:(?<![\w.>)])(?:[\w\[\]]+(?:\(\))?(?:->|\.))+)' if first else '') + re.escape(w[0])
                first = False
            else:
                out += re.escape(w[0])
        out += re.escape(body[at:])
        if first:
            return
        pat = out if back else r'(?m)(?<=^)(?P<IND> *)' + out + ';$'
        self.rules.setdefault((c, name), (re.compile(pat), name, ps, back))

    def fold(self, t, cls):
        for (c, _), (pat, name, ps, back) in sorted(self.rules.items(), key=lambda x: -len(x[1][0].pattern)):
            def put(m):
                o = m['OBJ']
                if o.startswith('this'):
                    o = ''
                s = '%s%s(%s)' % (o, name, ', '.join(m[p].strip() for p in ps))
                return s if back else m['IND'] + s + ';'
            t = pat.sub(put, t)
        return t
