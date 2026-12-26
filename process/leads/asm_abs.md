# `abs.s` as a wall for the order of the others: a helper of the programmers

**State: decided, 26 December 2026: `fpuAbs` of `include/fpu.h` is the helper.** Five functions in five files match with it and with no natural form; a second, fresh agent tried to refute it and could not; it is one instruction, built like `fpuSqrt`. Use `fabsf` first, `fpuAbs` where the order asks for it.
What did change: "beside `fabsf`" is not proven. No function that we know needs `fabsf`; the helper fits every one, so it may have been the only form in the game.

The helper, built like `fpuSqrt` of `fpu.h`:
`inline f32 fpuAbs(f32 x) { f32 r; __asm__ __volatile__("abs.s %0, %1" : "=f"(r) : "f"(x)); return r; }`
(Written in place with `"0"(x)`, or as a macro with `({ })`, it gives the same code. With `"memory"` it does not: `esp35::setup` would load `m_pEst` again.)

| function | `fabsf` | loop that runs once | the helper without `volatile` | the helper |
| --- | --- | --- | --- | --- |
| `cEmad::checkEnter` (0x28e580), 145 instructions | 97.24% | MATCH | 97.24% | MATCH |
| `cSceAtManager::hitCheckUnit` (0x2c1ae0), 121 | 97.52% | 99.18%, one `nop` too many | 97.52% | MATCH |
| `cOm5d::R1_hide`, 256 | 98.44% | 97.28%, one `nop` too many | 96.88% | MATCH |
| `esp22::drawOne` (0x2f34b0), 577 | 99.48% | MATCH | 97.24% | MATCH |
| `esp35::setup`, 74 | 93.24% | 96.00%, one `nop` too many | 93.24% | MATCH |
| `searchNearPoint`, 217 (open for other reasons) | 90.32% | not tried | not tried | 94.93%: `abs.s` stands where the game has it |
| `esp35::Trans`, 79 | MATCH | 98.75% | not tried | MATCH |
| `cBgm::MoveTrack`, 275 | MATCH | 91.52% | not tried | MATCH, with `f32 rest = m_VolEnd[i] - getVol(i); if (fpuAbs(m_VolAdd[i]) > fpuAbs(rest))` (99.27% with the line as it stands) |

The second agent compiled the first five and the last two again, `fabsf` against the helper (`MoveTrack` with `fabsf`: only that the landed file still matches). The other two columns are from the first one.

## Why nothing else gives it

- In `checkEnter`, `hitCheckUnit` and `R1_hide` a constant is loaded behind `abs.s` that shares no register and no memory with it. No type, `volatile`, reference or alias can order these two; only a border for everything can.
  The compiler has these: a loop note, a call, a branch or label, a volatile `asm`.
- **Loop note**: it aligns the next label to 8, however far away it is. That label is not a multiple of 8 in `hitCheckUnit`, `R1_hide` and `esp35::setup`. The piece `z - end` of the effects stands five times in the game
  (`esp01`, `esp08`, `esp18`, `esp22`, `espWork`): behind it the label is aligned in three and not in two (`esp18`, `espWork`). Tried also: a loop in front of or behind the number, dead loops, `for (;;)`, `while (1)` with `break`, `continue`, a loop behind the `return`.
- **Branch that disappears again** (`if (p) r = fabsf(x); else r = fabsf(x);`, both arms equal): the nearest rival, a border without any `nop`. On a number the comparison stays (`esp35::setup`: 6 instructions more).
  On a pointer that is in a register anyway (`this`, `unit`, `pParam`) nothing stays, and the order comes right, but no function matches: the result lives across a block and gets another register than the number
  (`abs.s $f1, $f0`, the game has `$f0, $f0`). `hitCheckUnit` 98.35%, `R1_hide` 98.83%, `checkEnter` 81.08%, `esp35::setup` 98.67% with both assignments in the arms (one `lw` of `m_pEst` too many; with a local for it 93.24%). Tried as inline function, by value and by
  reference, macro, `? :`, statement. And nobody writes it: the condition has nothing to do with the number.
- **Empty `asm`** beside `fabsf` (in front, behind, both, with the number as operand): 89 to 93%. The game stores the result directly behind `abs.s`; with a separate border the compiler puts a load between.
- `esp35::setup`, about 75 forms, none better than 93.24% without a loop note, a branch with equal arms or the `asm`: `volatile` parameter, result, reference, pointer, member; union; the bits as a whole number; `double`; statement expression; `goto`, label, `switch`; class with constructor, conversion
  or destructor; static member function; template; nested inline functions, result by reference; hard register; `x < 0 ? -x : x` in all spellings (the compiler makes a branch of it, never `abs.s`); `sqrtf(x * x)`; a local for `m_pEst`; other orders of the statements.
- 26 options of the compiler, one at a time beside the usual ones: none better than 93.24%.

## The places that are not written yet speak for it

Small functions with the same expression, compiled with both forms and held against the game's code (order of the instructions around `abs.s`):

| place | `fabsf` | the helper |
| --- | --- | --- |
| `cOmThrow` 0x1c6630: `m *= -r; if (abs(m) > abs(n))` | both loads first, the store behind the comparison | as the game: store, `abs.s`, load, `abs.s` |
| `DogRace` 0x1ec788: `d[0] = abs(x - a); d[1] = abs(x - b)` | both `sub.s`, then both `abs.s` | as the game |
| module `r501`, `inline.s` 0x6284: `if (abs(x) < 0.25f)`, twice. No `-g` there | the constant in front of the conversions, the second `mul.s` behind the comparison | as the game |
| `cGameObj` 0x2a766c: `abs(a - b) > 3.0f` | the constant in front of `sub.s` | as the game |
| `esp01`, `esp08`, `esp18`, `espWork`: `abs(z - end) / (w * 2)` | `sll` in front of `mtc1` | as the game |

- `file_1038e0` 0x106534 (`abs.s`, store, `abs.s`) points the same way. `cIDBase` (6, `sub.s sub.s abs.s abs.s`) comes from both, with the helper when the two differences are locals first.
- `cCamera`, `cCockRader`, `cOl21`, `capVu0Atan2` were looked at only: nothing in them speaks against the helper. `IK` and `cOm4f` have constants and addresses behind `abs.s` as well.
- 39 `abs.s` in `asm/` at the time of the first count; none was found that needs `fabsf`.

## What is left against it

`abs.s` is an instruction that the compiler makes from `fabsf` by itself. The proof is the order alone, not an instruction that C++ cannot give. So it rests on the list of borders above being complete: the branch with equal arms was missing in the first version of these notes,
and it comes within 2 to 4 registers in two of the five.

## If it comes

`fpuAbs` of `fpu.h` is now the loop, marked FAKE. The helper takes its place, the mark goes, and `hitCheckUnit`, `R1_hide` and `esp35::setup` land from `process/parked/`; `esp08::draw` and `esp18::Trans` lose their extra `nop`.
`fabsf` in `cBgm` and `esp35::Trans` matches and can stay.
