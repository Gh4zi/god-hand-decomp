"""m2c with the knowledge of draft_types.py: the operations of the vector unit, members, methods, references, virtual calls. draft.py uses it.

    text = decompile(known, func)        C++ statements, still with the names temp_.., var_.. of m2c
"""
import contextlib
import copy
import inspect
import io
import os
import re
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, '..', '..', 'tools'), '/opt/m2c']
sys.setrecursionlimit(20000)
import m2c.arch_mips as am  # noqa: E402

_s = inspect.getsource(am.MipseeArch)
if _s.count('stack_offset += 4') == 1:                       # an argument on the stack takes 8 bytes here
    exec(_s.replace('stack_offset += 4', 'stack_offset += 8'), am.__dict__)
import m2c.main as mm  # noqa: E402
import m2c.translate as tr  # noqa: E402
import m2c.evaluate as ev  # noqa: E402
import m2c.types as ty  # noqa: E402
import m2c.options as opt  # noqa: E402
from m2c.instruction import Instruction, StackLocation  # noqa: E402
from m2c.asm_instruction import AsmAddressMode, Register  # noqa: E402
import funcasm  # noqa: E402
import switches  # noqa: E402

mm.MipseeArch = am.MipseeArch
FUNCTIONS = set()                                            # the names of all functions of the image
KNOWN = None                                                 # draft_types.Known of this run

# ---------------------------------------------------------------- the vector unit
M = r'(-?(?:0x\w+)?\(\$\w+\))'
PRIMS = [(re.compile(p), r) for p, r in (
    (r'lqc2 \$vf4, %s; mfc1 \$\w+, (\$f\d+); qmtc2\.ni \$\w+, \$vf5; vmulx\.xyz \$vf4, \$vf4, \$vf5x; sqc2 \$vf4, %s(?:; |$)' % (M, M), 'vscale'),
    (r'lqc2 \$vf4, %s; mfc1 \$\w+, (\$f\d+); qmtc2\.ni \$\w+, \$vf5; vaddx\.xyz \$vf4, \$vf4, \$vf5x; sqc2 \$vf4, %s(?:; |$)' % (M, M), 'vadds'),
    (r'lqc2 \$vf4, %s; mfc1 \$\w+, (\$f\d+); qmtc2\.ni \$\w+, \$vf5; vsubx\.xyz \$vf4, \$vf4, \$vf5x; sqc2 \$vf4, %s(?:; |$)' % (M, M), 'vsubs'),
    (r'lqc2 \$vf4, %s; lqc2 \$vf5, %s; vadd\.xyz \$vf4, \$vf4, \$vf5; sqc2 \$vf4, %s(?:; |$)' % (M, M, M), 'vadd'),
    (r'lqc2 \$vf4, %s; lqc2 \$vf5, %s; vsub\.xyz \$vf4, \$vf4, \$vf5; sqc2 \$vf4, %s(?:; |$)' % (M, M, M), 'vsub'),
    (r'lqc2 \$vf4, %s; lqc2 \$vf5, %s; vmul\.xyz \$vf4, \$vf4, \$vf5; sqc2 \$vf4, %s(?:; |$)' % (M, M, M), 'vmul'),
    (r'vmove\.xyzw \$vf4, \$vf0; vmr32\.xyzw \$vf5, \$vf4; vmr32\.xyzw \$vf6, \$vf5; vmr32\.xyzw \$vf7, \$vf6; sqc2 \$vf4, %s; sqc2 \$vf5, %s; sqc2 \$vf6, %s; sqc2 \$vf7, %s(?:; |$)'
     % (M, M, M, M), 'vunit'),
    (r'lqc2 \$vf4, %s; lqc2 \$vf5, %s; lqc2 \$vf6, %s; lqc2 \$vf7, %s; sqc2 \$vf4, %s; sqc2 \$vf5, %s; sqc2 \$vf6, %s; sqc2 \$vf7, %s(?:; |$)' % ((M,) * 8), 'mcopy'),
    (r'lqc2 \$vf4, %s; sqc2 \$vf4, %s(?:; |$)' % (M, M), 'vcopy'),
    (r'sqc2 \$vf0, %s(?:; |$)' % M, 'vinit'),
)]
ISV = re.compile(r'(?:lqc2|sqc2|vadd|vsub|vmul|vmove|vmr32|qmtc2|mfc1)\S*\s')


def bare(l):
    return re.sub(r'\s+', ' ', re.sub(r'^\s*/\*.*?\*/\s*', '', l)).strip()


def vectors(text):
    """Every group of instructions of an inline function of include/vu0.h becomes one instruction of our own."""
    out, L, i = [], text.split('\n'), 0
    while i < len(L):
        j = i
        while j < len(L) and j < i + 12 and ISV.match(bare(L[j])):
            j += 1
        s = '; '.join(bare(x) for x in L[i:j])
        for p, name in PRIMS if j > i else ():
            m = p.match(s)
            if m:
                g = list(m.groups())
                n = m.group().rstrip('; ').count(';') + 1
                if name in ('vscale', 'vadds', 'vsubs'):
                    a = [g[2], g[0], g[1]]
                elif name in ('vadd', 'vsub', 'vmul'):
                    a = [g[2], g[0], g[1]]
                elif name == 'vunit':
                    a = [g[3]]
                elif name == 'mcopy':
                    a = [g[4], g[0]]
                elif name == 'vcopy':
                    a = [g[1], g[0]]
                else:
                    a = g
                out.append(re.match(r'\s*/\*.*?\*/\s*', L[i]).group() + '%s.fictive %s' % (name, ', '.join(a)))
                i += n
                break
        else:
            out.append(L[i])
            i += 1
    text = '\n'.join(out)
    # sqrtf() is followed by a test for a negative number, fpuSqrt() is not
    text = re.sub(r'(\*/\s+)sqrt\.s(\s+(\$f\d+), .*\n)(?!(?:.*nop\n)*.*c\.(?:eq|un)\.s\s+\3, \3)', r'\1fpusqrt.s\2', text)
    return text


@tr.dataclass(frozen=True, eq=False)
class VecExpr(tr.Expression):
    """What an inline function of cVec gives."""
    op: str
    args: tuple
    type: tr.Type

    def dependencies(self):
        return list(self.args)

    def format(self, fmt):
        a = [x.format(fmt) for x in self.args]
        if self.op == 'copy':
            return 'cVec(%s)' % a[0]
        if self.op == 'init':
            return 'cVec()'
        if self.op == 'unit':
            return 'UNIT'
        return '%s %s %s' % (a[0], self.op, a[1])


OPS = {'vscale': '*', 'vadds': '+', 'vsubs': '-', 'vadd': '+', 'vsub': '-', 'vmul': '*', 'vcopy': 'copy', 'vinit': 'init', 'vunit': 'unit', 'mcopy': 'copy'}
_parse = am.MipseeArch.parse.__func__


def vtype(info, name):
    t = info.global_info.typemap.structs.get(name) if False else None
    import m2c.c_types as ct
    from m2c_pycparser import c_ast as ca
    del t, ct
    return ty.Type.ctype(ca.TypeDecl(name, [], None, ca.IdentifierType([name])), info.global_info.arch, info.global_info.typemap, info.global_info.typepool)


def parse(cls, mnemonic, args, meta):
    base = mnemonic[:-8] if mnemonic.endswith('.fictive') else ''
    if base not in OPS:
        return _parse(cls, mnemonic, args, meta)
    size = 64 if base in ('vunit', 'mcopy') else 16
    ins, outs = [], []

    def stack(a):
        if isinstance(a, AsmAddressMode) and a.base == cls.stack_pointer_reg:
            loc = StackLocation.from_offset(a.addend)
            if loc is not None:
                return [tr.replace(loc, offset=loc.offset + k) for k in range(0, size, 4)]
        return []
    outs = stack(args[0])
    for k, a in enumerate(args):
        if isinstance(a, AsmAddressMode):
            ins.append(a.base)
            if k:
                ins += stack(a)
        elif isinstance(a, Register):
            ins.append(a)

    def eval_fn(s, a):
        info = s.stack_info
        t = vtype(info, 'cVec' if size == 16 else 'cMatrix')

        def load(k, store=False):
            r = a.memory_ref(k)
            if isinstance(r, tr.AddressMode) and not info.is_stack_reg(r.base):
                a.regs[r.base].type.unify(ty.Type.ptr(t))
            e = ev.deref(r, a.regs, info, size=size, store=store)
            e.type.unify(t)
            return e
        src = [load(k) if isinstance(args[k], AsmAddressMode) else tr.as_f32(a.reg(k)) for k in range(1, len(args))]
        dst = load(0, True)
        if isinstance(dst, tr.LocalVar):
            info.add_local_var(dst)
        st = VecStmt(VecExpr(OPS[base], tuple(src), t), dst)
        st.source.use()
        dst.use()
        s.prevent_later_value_uses(dst)
        s.prevent_later_function_calls()
        s.write_statement(st)
    return Instruction(mnemonic=mnemonic, args=args, meta=meta, inputs=ins, clobbers=[], outputs=outs, jump_target=None, function_target=None,
                       has_delay_slot=False, is_branch_likely=False, is_conditional=False, is_return=False, is_load=False, is_store=True, eval_fn=eval_fn)


class VecStmt(tr.Statement):
    def __init__(self, source, dest):
        self.source, self.dest = source, dest

    def should_write(self):
        return True

    def format(self, fmt):
        d = self.dest.format(fmt)
        e = self.source
        if e.op not in ('copy', 'init', 'unit') and e.args[0].format(fmt) == d:
            return '%s %s= %s;' % (d, e.op, e.args[1].format(fmt))
        return '%s = %s;' % (d, e.format(fmt))


am.MipseeArch.parse = classmethod(parse)
D1 = am.MipseeArch.instrs_destination_first
D1['fpusqrt.s'] = lambda a: ev.fn_op('fpuSqrt', [tr.as_f32(a.reg(1))], ty.Type.f32())
D1['cvt.w.s'] = lambda a: ev.fn_op('ftoi', [tr.as_f32(a.reg(1))], ty.Type.s32())
D1['min.s'] = lambda a: ev.fn_op('fpuMin', [tr.as_f32(a.reg(1)), tr.as_f32(a.reg(2))], ty.Type.f32())
D1['max.s'] = lambda a: ev.fn_op('fpuMax', [tr.as_f32(a.reg(1)), tr.as_f32(a.reg(2))], ty.Type.f32())


# ---------------------------------------------------------------- how an expression is written
def tname(t):
    """The class behind a pointer type, or ''."""
    q = t.get_pointer_target()
    s = q.get_struct_declaration() if q else None
    return (s.typedef_name or s.tag_name or '') if s else ''


def derived(a, b):
    """class a is b or comes from it"""
    import draft_types as dt
    db = KNOWN.db
    n = next((x for x in db.structs if dt.ident(x) == a), None)
    todo = [n] if n else []
    while todo:
        x = todo.pop()
        if dt.ident(x) == b:
            return True
        for _, k in db.structs[x].bases if x in db.structs else ():
            u = db.get(k)
            if u:
                todo.append(u.name)
    return False


def strip_cast(e):
    """A pointer without the casts that C++ does by itself."""
    x = tr.late_unwrap(e)
    while isinstance(x, tr.Cast) and x.reinterpret and x.type.is_pointer() and x.expr.type.is_pointer():
        a, b = tname(x.expr.type), tname(x.type)
        if not a or not b or a == b or derived(a, b):
            x = tr.late_unwrap(x.expr)
        else:
            break
    return x


def argument(e, i, f, fmt):
    while isinstance(e, tr.CommentExpr):
        e = e.expr
    ref = i < len(f.refs) and f.refs[i]
    cxx = f.args[i] if i < len(f.args) else ''
    u = tr.late_unwrap(e)
    if '*' in cxx or ref or '[' in cxx or cxx == 'MTX_ROWS':
        x = strip_cast(e)
        vec = isinstance(x, tr.Cast) and isinstance(tr.late_unwrap(x.expr), tr.AddressOf)
        if vec and re.search(r'f32|float', cxx):
            x = tr.late_unwrap(x.expr)
        if isinstance(x, tr.Literal) and x.value == 0 and not ref:
            return '0'
        if ref:
            if isinstance(x, tr.AddressOf):
                return x.expr.format(fmt)
            s = x.format(fmt)
            return s[1:] if s.startswith('&') else '*' + s
        s = tr.format_expr(x, fmt)
        g = x.expr if isinstance(x, tr.AddressOf) else x
        if isinstance(g, tr.GlobalSymbol) and g.c_symbol_name in FUNCTIONS:                       # a function handed on
            import demangle as dm
            q = dm.parse(g.c_symbol_name)
            return ('(void *)' if 'void' in cxx else '') + ('%s%s' % (q.cls + '::' if q.cls else '', q.base) if q and q.base else g.c_symbol_name)
        if re.search(r'f32|float', cxx) and tname(x.type) in ('cVec', 'cMatrix'):
            return s[1:] if s.startswith('&') else '*' + paren(s)
        return s
    if cxx in ('float', 'f32') and isinstance(u, tr.Literal) and u.value == 0:
        return '0.0f'
    if cxx == 'bool' and isinstance(u, tr.Literal) and u.value in (0, 1):
        return ('false', 'true')[u.value]
    s = tr.format_expr(e, fmt)
    if isinstance(u, tr.Literal) and cxx not in ('float', 'f32'):
        s = re.sub(r'^\((?:u8|s8|u16|s16|s32|u32)\) ', '', s)
        s = re.sub(r'^(\d+|0x\w+)U$', r'\1', s)
        t = cxx.split('::')[-1]
        if re.fullmatch(r'-?(?:\d+|0x\w+)', s) and re.match(r'[A-Za-z_]', t) and (t in KNOWN.db.enums or t[:1] == 'e' and t[1:2].isupper()):
            return '(%s)%s' % (cxx, s)
    return s


_call = tr.FuncCall.format


def call(self, fmt):
    target = tr.late_unwrap(self.function)
    while isinstance(target, tr.Cast):
        target = tr.late_unwrap(target.expr)
    if isinstance(target, tr.AddressOf):
        target = target.expr
    while isinstance(target, tr.EvalOnceExpr):               # the address of the function in a local
        target = tr.late_unwrap(target.wrapped_expr)
    if isinstance(target, tr.StructAccess) and target.late_field_path():
        n = target.late_field_path()[-1]
        f = KNOWN.vfn.get(n)
        if f and self.args:
            rest = list(self.args)
            to = result_place(rest.pop(0), fmt) if getattr(f, 'hidden', '') and len(rest) > 1 else ''
            t = receiver(rest[0]) or StructAccessBase(target)
            a = ', '.join(argument(x, i, f, fmt) for i, x in enumerate(rest[1:1 + len(f.args)]))
            if f.kind == 'vdtor':
                return 'delete %s' % t
            s = '%s%s(%s)' % ('' if t == 'this' else t[1:] + '.' if t.startswith('&') else paren(t) + '->', f.base, a)
            if to:
                return '%s = %s' % (to, s)
            return ('&' if f.retref else '') + s
    f = KNOWN.fn.get(target.c_symbol_name) if isinstance(target, tr.GlobalSymbol) else None
    if not f:
        m = re.match(r'pmf_(\d+)$', target.c_symbol_name) if isinstance(target, tr.GlobalSymbol) else None
        if m and len(self.args) > 1:
            o = strip_cast(self.args[0]).format(fmt)
            i = tr.format_expr(self.args[1], fmt)
            return '(%s->*PMF_%s[%s])(%s)' % (paren(o), m[1], re.sub(r'^\(\w+\) ', '', i), ', '.join(tr.format_expr(x, fmt) for x in self.args[2:]))
        return _call(self, fmt)
    a = list(self.args)
    if getattr(f, 'hidden', '') and a and f.kind != 'ctor':
        to = result_place(a.pop(0), fmt)
        f2 = copy.copy(f)
        f2.hidden = ''
        try:
            KNOWN.fn[target.c_symbol_name] = f2
            return '%s = %s' % (to, call(tr.FuncCall(self.function, a, self.type), fmt))
        finally:
            KNOWN.fn[target.c_symbol_name] = f
    if '...' not in f.args:
        a = a[:len(f.args) + bool(f.cls and not f.static)]
    if f.cls and not f.static:
        if not a:
            return _call(self, fmt)
        o = strip_cast(a.pop(0))
        obj = o.format(fmt)
        rest = ', '.join(argument(x, i, f, fmt) for i, x in enumerate(a))
        t = tname(o.type)
        up = t and t != f.cls and derived(t, f.cls) and has(t, f)
        base = ('%s::' % f.cls if up else '') + f.base
        if isinstance(o, tr.Cast):                           # C++ does not take the pointer of another class
            obj = '(%s)' % obj
        if f.kind == 'ctor':
            s = '%s = %s(%s)' % (obj[1:] if obj.startswith('&') else '*' + obj, f.cls, rest) if obj != 'this' else '%s(%s)' % (f.cls, rest)
            return s
        if f.kind == 'dtor':
            return '%s->~%s()' % (paren(obj), f.cls.split('::')[-1])
        if f.kind == 'oper' and f.base == 'operator=':
            return '%s = %s' % (obj[1:] if obj.startswith('&') else '*' + obj, rest)
        if obj == 'this':
            s = '%s(%s)' % (base, rest)
        elif obj.startswith('&'):
            s = '%s.%s(%s)' % (paren(obj[1:]), base, rest)
        else:
            s = '%s->%s(%s)' % (paren(obj), base, rest)
    else:
        n = f.base if f.cls == '' or f.decl or f.kind != 'func' else f.base
        s = '%s%s(%s)' % (f.cls + '::' if f.cls else '', n, ', '.join(argument(x, i, f, fmt) for i, x in enumerate(a)))
    return ('&' if f.retref else '') + s


def result_place(e, fmt):
    """Where a function writes the object that it returns."""
    s = tr.format_expr(strip_cast(e), fmt)
    return s[1:] if s.startswith('&') else '*' + paren(s)


def receiver(e):
    """object + table->d5, the first argument of a virtual call : the object"""
    e = tr.late_unwrap(e)
    while isinstance(e, tr.Cast):
        e = tr.late_unwrap(e.expr)
    if isinstance(e, tr.BinaryOp) and e.op == '+':
        for a, b in ((e.left, e.right), (e.right, e.left)):
            b = tr.late_unwrap(b)
            while isinstance(b, (tr.Cast, tr.EvalOnceExpr)):
                b = tr.late_unwrap(b.expr if isinstance(b, tr.Cast) else b.wrapped_expr)
            if isinstance(b, tr.StructAccess) and re.fullmatch(r'd\d+', str((b.late_field_path() or [''])[-1])):
                o = strip_cast(a)
                s = o.format(tr.Formatter())
                return '(%s)' % s if isinstance(o, tr.Cast) else s
    return ''


def StructAccessBase(target):
    """this->vtbl->v3_X : the object"""
    v = tr.late_unwrap(target.struct_var)
    while isinstance(v, tr.StructAccess):
        p = v.late_field_path()
        if p and p[-1] == 'vtbl':
            o = tr.late_unwrap(v.struct_var)
            s = strip_cast(o).format(tr.Formatter())
            path = [x for x in p[1:-1] if x != 'base']
            return s if not path else '&' + s + '->' + '.'.join(map(str, path))
        break
    return 'UNKNOWN_OBJECT'


def has(cls, f):
    """The class cls or one between it and f.cls has a function of this name of its own."""
    import draft_types as dt
    db = KNOWN.db
    t = db.structs.get(cls) or next((db.structs[x] for x in db.structs if dt.ident(x) == cls), None)
    while t is not None and t.name != f.cls:
        if f.base in t.methods:
            return True
        t = db.get(t.bases[0][1]) if t.bases else None
    return False


def paren(s):
    return s if re.fullmatch(r'[\w.\[\]]+(?:(?:->|\.)[\w.\[\]]+|\([^()]*\))*', s) else '(%s)' % s


tr.FuncCall.format = call
_access = tr.StructAccess.format


def access(self, fmt):
    s = _access(self, fmt)
    v = tr.late_unwrap(self.struct_var)
    if isinstance(v, tr.FuncCall):
        q = v.format(fmt)
        if q.startswith('&'):
            s = s.replace('(%s)->' % q, q[1:] + '.', 1).replace(q + '->', q[1:] + '.', 1)
    if self.late_field_path() is None:
        q = v.type.get_pointer_target()
        n = q.get_size_bytes() if q and not q.is_struct() else None
        if n and self.offset and self.offset % n == 0 and not isinstance(v, tr.AddressOf):      # a pointer to plain numbers
            return '%s[%d]' % (paren(v.format(fmt)), self.offset // n)
        m = re.search(r'(?:->|\.)unk[0-9A-F]+$', s)
        if m:
            return s + '__' + coded(self.type, fmt)
        if not self.offset and not n and not (q and q.is_struct()) and s.startswith('*'):         # *p of a pointer to nothing known
            return '%s->unk0__%s' % (paren(v.format(fmt)), coded(self.type, fmt))
    return s


def coded(t, fmt):
    """A type as a part of a name: draft_text.py makes FIELD(type, object, offset) of unk8__s32, and s32 * of s32P"""
    s = t.format(fmt).replace('?', 's32')
    s = re.sub(r'\s*\*', 'P', s)
    return s if re.fullmatch(r'\w+', s) and s != 'void' else 's32'


tr.StructAccess.format = access
_cast = tr.Cast.format


def cast(self, fmt):
    if self.reinterpret and self.type.is_pointer() and self.expr.type.is_pointer():
        x = strip_cast(self)
        if x is not self:
            return x.format(fmt)
    return _cast(self, fmt)


tr.Cast.format = cast
_binary = tr.BinaryOp.format
PREC = {'*': 12, '/': 12, '%': 12, '+': 11, '-': 11, '<<': 10, '>>': 10, '<': 9, '>': 9, '<=': 9, '>=': 9, '==': 8, '!=': 8, '&': 7, '^': 6, '|': 5, '&&': 4, '||': 3}


def binary(self, fmt):
    s = _binary(self, fmt)
    adj = self.normalize_for_formatting()
    if adj is not self or self.op in tr.PSEUDO_FUNCTION_OPS:
        return s
    l, r = tr.late_unwrap(self.left), tr.late_unwrap(self.right)
    # brackets that a person would not write
    for e, side in ((l, 0), (r, 1)):
        if isinstance(e, tr.BinaryOp) and e.op in PREC and self.op in PREC:
            t = e.format(fmt)
            a, b = PREC[e.op], PREC[self.op]
            if t.startswith('(') and t.endswith(')') and a > b and (b in (8, 9, 11, 3, 4)) and a not in (10, 7, 6, 5) and not (b == 3 and a == 4):
                if side == 0 and s.startswith('(' + t):
                    s = '(' + t[1:-1] + s[1 + len(t):]
                elif side == 1 and s.endswith(t + ')'):
                    s = s[:-len(t) - 1] + t[1:-1] + ')'
    return s


tr.BinaryOp.format = binary
_symbol = tr.GlobalSymbol.format


def symbol(self, fmt):
    s = _symbol(self, fmt)
    return SYM.get(s, s)


SYM = {}
tr.GlobalSymbol.format = symbol

_store = tr.StoreStmt.format


def store(self, fmt):
    s = _store(self, fmt)
    if not self.dest.type.is_struct() or not self.source.type.is_struct():
        s = re.sub(r'^([vm][0-9A-F]+) ((?:[-+*/])?=)', r'\1.x \2', s)
    return s


tr.StoreStmt.format = store
_region = tr.StackInfo.in_subroutine_arg_region


def region(self, *a, **k):
    n = [f for f in KNOWN.fn.values() if len(f.args) > 7] if KNOWN else [1]
    return _region(self, *a, **k) if any(f.mangled in CALLED for f in n if n != [1]) else False


CALLED = set()
tr.StackInfo.in_subroutine_arg_region = region

# ---------------------------------------------------------------- one function
_memo = {}
_build = mm.build_typemap


def typemap(paths, arch, use_cache=False):
    k = tuple(open(p).read() for p in paths)
    if k not in _memo:
        _memo.clear()
        _memo[k] = _build(paths, arch, use_cache=False)
    return _memo[k]


mm.build_typemap = typemap


def stack_of(text, name):
    """The declaration of the frame: where the vectors and matrices stand in it."""
    m = re.search(r'addiu\s+\$sp, \$sp, -(0x\w+|\d+)', text)
    if not m:
        return ''
    size, at = int(m.group(1), 0), {}
    for op, a in re.findall(r'(\w+)\.fictive (.*)', text):
        for k, o in enumerate(re.findall(r'(0x\w+|-0x\w+)?\(\$(sp)\)|\(\$(?!sp)\w+\)', a)):
            if o[1] == 'sp':
                n = int(o[0] or '0', 16)
                if op not in ('vunit', 'mcopy'):
                    ALL.setdefault(name, {})[n] = 'cVec'
                at[n] = max(at.get(n, 0), 64 if op in ('vunit', 'mcopy') else 16)
    kind = {}
    for a, (t, n) in OBJECTS.get(name, {}).items():
        if n >= at.get(a, 0) and not any(a < b < a + n and at[b] > n for b in at):
            at[a], kind[a] = n, t
    for a in EXTRA.get(name, ()):
        at.setdefault(a, 16)
    if KNOWN_ROWS is not None:
        for a in at:
            if at[a] == 16:
                ALL.setdefault(name, {}).setdefault(a, 'cVec')
        KNOWN_ROWS[name] = {o: sorted((b - o) // 16 for b, k in ALL.get(name, {}).items() if k == 'cVec' and o <= b < o + 64) for o in at if at[o] == 64}
    out, p = [], 0
    for o in sorted(at):
        if o < p or o + at[o] > size:
            continue
        if o > p:
            out.append('u8 _sp%X[%d];' % (p, o - p) if False else pad(p, o))
        t = kind.get(o) or ('cVec' if at[o] == 16 else 'cMatrix')
        out.append('%s %s%X;' % (t, {'cVec': 'v', 'cMatrix': 'm'}.get(t, 'o'), o))
        p = o + at[o]
    if not out:
        return ''
    if p < size:
        out.append(pad(p, size))
    return 'struct _m2c_stack_%s { %s };\n' % (name, ' '.join(out))


def pad(a, b):
    return ' '.join('s32 sp%X;' % x for x in range(a, b, 4))


_info = tr.get_stack_info


def get_stack_info(function, state, global_info, *a, **k):
    """What the frame holds beside the vectors has no type yet: m2c finds one for each place."""
    t = global_info.typepool.get_struct_by_tag_name('_m2c_stack_%s' % function.name, global_info.arch, global_info.typemap)
    if t is not None:
        t.fields[:] = [x for x in t.fields if not re.fullmatch(r'sp[0-9A-F]+', x.name)]
    return _info(function, state, global_info, *a, **k)


tr.get_stack_info = get_stack_info
EXTRA, OBJECTS, ALL = {}, {}, {}
KNOWN_ROWS = None                                            # {function: {place of a matrix: [rows that are vectors in another block]}}


def objects(known, f, text):
    """{place in the frame: (class, size)}, from the functions that get the address"""
    import draft_types as dt
    L = [bare(l) for l in text.split('\n')]
    end = [int(m[1] or '0', 16) for l in L for m in [re.match(r's[dq] \$(?:s\d|ra|fp|gp), (0x\w+)?\(\$sp\)$', l)] if m]
    end = min(end) if end else 1 << 16
    size = {dt.ident(n): t.size for n, t in known.db.structs.items() if n}
    regs, out = {}, {}

    every = ALL.setdefault(am_name(f.name), {})

    def note(r, t, floats=False):
        n = size.get(t, 0)
        o = regs.get(r)
        if o is not None and t == 'cVec' and not floats:
            every[o] = t
        if o is None or not n or o + n > end or o % 16 and t in ('cVec', 'cMatrix'):
            return
        if o not in out or n > out[o][1] or n == out[o][1] and not floats:
            out[o] = t, n

    def step(l):
        m = re.match(r'(\S+) (\$\w+)(?:, (.*))?$', l)
        if not m or re.match(r's[bhwdq]\b|s[wd]c|b|jr|c\.|mult|div$|mt', m[1]):
            return
        op, d, a = m[1], m[2], (m[3] or '').split(', ')
        o = None
        if op == 'addiu' and a[0] == '$sp':
            o = int(a[1], 0)
        elif op == 'move' or op in ('daddu', 'addu') and a[-1] == '$zero':
            o = 0 if a[0] == '$sp' else regs.get(a[0])
        elif op == 'addiu' and a[0] in regs:
            o = regs[a[0]] + int(a[1], 0)
        if o is None:
            regs.pop(d, None)
        else:
            regs[d] = o
    i = 0
    while i < len(L):
        l = L[i]
        m = re.match(r'(jalr?) (\S+)$', l)
        if not m:
            step(l)
            i += 1
            continue
        if i + 1 < len(L):
            step(L[i + 1])
        g = known.fn.get(am_name(m[2])) if m[1] == 'jal' else None
        if g:
            k = 0
            if getattr(g, 'hidden', ''):
                note('$a0', g.hidden)
                k = 1
            if g.cls and not g.static:
                note('$a%d' % k, dt.ident(g.cls))
                k += 1
            for x in g.args:
                if re.fullmatch(r'(?:const )?(?:float|f32)', x):
                    continue
                r = '$a%d' % k if k < 8 else ''
                k += 1
                t = re.sub(r'\b(?:const|struct|class)\b', '', x).strip()
                if 'MTX_ROWS' in t or re.search(r'(?:float|f32) ?\((?:[*&]|const|\s)*\) ?\[4\]', t):
                    note(r, 'cMatrix')
                elif re.fullmatch(r'(?:float|f32) ?[*&]', t):
                    note(r, 'cVec', True)
                elif re.fullmatch(r'\w+ ?[*&]?', t) and ('*' in t or '&' in t or known.byaddress(t)):
                    note(r, t.rstrip('*& '))
        for r in list(regs):
            if not re.match(r'\$(?:s\d|fp)$', r):
                del regs[r]
        i += 2
    return out


def asm(known, f):
    void = known.fn[am_name(f.name)].ret == 'void'
    text = funcasm.render(known.img, f, draft=True)

    def at(m):                                                 # D_005CB010 -> the variable it belongs to
        a = int(m.group(1), 16)
        n = known.img.label(a)
        return re.sub(r'[$.]', '_', n) if '+' in n and n.split('+')[0] in known.globals and 'probe__' + n.split('+')[0] in known.db.vars else m.group()
    text = re.sub(r'(?<=[(])D_([0-9A-F]{8})(?=\))', at, text)
    text = re.sub(r'(\*/\s+)(?:daddu|addu|or) +(\$\w+), \$sp, \$zero', r'\1move        \2, $sp', text)
    text = vectors(text)
    try:
        text = switches.rewrite(text, void)
    except Exception as e:
        print('switches: %r' % e, file=sys.stderr)
    OBJECTS[am_name(f.name)] = objects(known, f, text)
    # a vector whose address goes to a function
    ex, regs = set(), {}
    for l in text.split('\n'):
        l = bare(l)
        m = re.match(r'(?:d?addiu)\s+(\$a\d|\$t[0-3]), \$sp, (0x\w+)$', l) or re.match(r'move (\$a\d|\$t[0-3]), \$(sp)$', l)
        if m:
            regs[m.group(1)] = 0 if m.group(2) == 'sp' else int(m.group(2), 16)
            continue
        m = re.match(r'jalr?\s+(\w+)', l)
        if m or getattr(asm, 'late', None):
            pass
        if m:
            asm.late = m.group(1)
            continue
        if getattr(asm, 'late', None):
            g = known.fn.get(asm.late)
            asm.late = None
            if g:
                k = (1 if g.cls and not g.static else 0)
                for x in g.args:
                    if x in ('float', 'f32'):
                        continue
                    r = '$a%d' % k
                    k += 1
                    if re.search(r'\b(cVec|f32|float)\s*[*&]', x) and r in regs and regs[r] % 16 == 0:
                        ex.add(regs[r])
            regs = {}
    # four numbers side by side whose address is taken
    taken = {int(x, 16) for x in re.findall(r'addiu\s+\$\w+, \$sp, (0x\w+)', text)} | ({0} if re.search(r'move\s+\$\w+, \$sp', text) else set())
    stored, base = set(), {}
    for l in text.split('\n'):
        l = bare(l)
        m = re.match(r'addiu (\$\w+), \$sp, (0x\w+)$', l) or re.match(r'move (\$\w+), \$(sp)$', l)
        if m:
            base[m.group(1)] = 0 if m.group(2) == 'sp' else int(m.group(2), 16)
            continue
        m = re.match(r's(?:wc1|w) \$\w+, (0x\w+)?\((\$\w+)\)$', l)
        if m and (m.group(2) == '$sp' or m.group(2) in base):
            stored.add(int(m.group(1) or '0', 16) + base.get(m.group(2), 0))
    for a in taken:
        if a % 16 == 0 and {a, a + 4, a + 8, a + 12} <= stored:
            ex.add(a)
    EXTRA[am_name(f.name)] = ex
    return text


def am_name(n):
    return re.sub(r'[$.]', '_', n)


def decompile(known, f, text, context, extra=()):
    global KNOWN
    KNOWN = known
    if not FUNCTIONS:
        FUNCTIONS.update(f.name for f in known.img.funcs)
    CALLED.clear()
    CALLED.update(re.findall(r'jal\s+(\S+)', text))
    CALLED.update(x.mangled for n, x in known.fn.items() if n in CALLED)
    with tempfile.TemporaryDirectory(prefix='draft') as d:
        for e, t in (('f.s', text), ('f.c', context)):
            open(os.path.join(d, e), 'w', encoding='utf8').write(t)
        o = mm.parse_flags(['-t', 'mipsee-gcc-c', '--no-cache', '--context', d + '/f.c', *extra, d + '/f.s'])
        out, err = io.StringIO(), io.StringIO()
        with contextlib.redirect_stdout(out), contextlib.redirect_stderr(err):
            try:
                mm.run(o)
            except Exception as e:
                import traceback
                err.write(traceback.format_exc())
        return out.getvalue(), err.getvalue()
