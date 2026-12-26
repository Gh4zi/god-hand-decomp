"""tools/dk.sh python3 process/tools/test_draft.py: finished functions of a small file, drafted again, must match."""
import re
import subprocess
import sys

out = subprocess.run([sys.executable, 'process/tools/draft.py', '--unit', 'cOm05', '--test'], stdout=subprocess.PIPE, text=True).stdout
n = int(re.search(r'(\d+) match', out).group(1))
print('ok' if n >= 3 else 'FAIL\n' + out)
bad = n < 3
sys.path.insert(0, 'process/tools')
import draft_fix  # noqa: E402
import draft_text  # noqa: E402
for x, want in (('unk67C__s32 = 0;', 'FIELD(s32, this, 0x67C) = 0;'), ('(a + b->unk8__s32)->unk4__voidP;', 'FIELD(void *, a + FIELD(s32, b, 0x8), 0x4);'), ('v10.unk4__f32 + (&v20)->unk0__f32', 'v10.y + v20.x')):
    if draft_text.fields(x) != want:
        bad = print('FAIL', x, draft_text.fields(x)) or True
text = 'void f(const f32 *a) {\n    f32 *p;\n    eKind k;\n\n    p = a;\n    k = a[0] + n;\n    g(k, 3);\n}'
errors = [(4, "assignment to `f32 *' from `const f32 *' discards qualifiers"), (5, "conversion from `int' to `enum eKind'"), (6, "passing `int' as argument 2 of `g(int, eKind)' lacks a cast")]
got, good, _ = draft_fix.repair(text, errors, type('K', (), {'fn': {}}), {})
if not good or got != text.replace('    f32 *p', '    const f32 *p').replace('a[0] + n', '(enum eKind) (a[0] + n)').replace('3)', '(eKind) 3)'):
    bad = print('FAIL', got) or True
sys.exit(bad)
