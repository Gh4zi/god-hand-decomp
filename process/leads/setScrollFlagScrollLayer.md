# `setScrollFlagScrollLayer` (0x2da038, 74 functions, 18,576 bytes), `main` (0x30ac40, 27 functions): not in `src/` yet

Start: `newunit.py setScrollFlagScrollLayer`, then `draft.py --unit setScrollFlagScrollLayer` (75 s). Measured: 41 of 74 compile, 30 match untouched (4,472 bytes); nothing of it has landed.
They need only names and types. `main`: the first draft of `--unit main` gave a text of 1,854 lines, the scores were never read.

Seen in the drafts, not compiled by hand yet (guesses until they match):
- Buttons: each `SetAction...` has the function that the button calls right behind it. All test `m_Hp > 0`, `!func_0010B698()`, `g_EmManage.m_SlotWait <= 0`, most also `!CkPlCatched()`: one or two inline functions.
  The drafts of the setters fail only on the function pointer: `cActionButton::set` takes `void *`, write `(void *)func`.
- The called ones set the state of pl00: 0x2dba88 18, 0x2dbb90 19, 0x2dbca0 17 (`m_pTarget`, `field_0x648 = 20`), 0x2dbe08 45, 0x2dbf20 46, 0x2dc078 47, 0x2dc1d0 48, 0x2dca58 49, 0x2dccd0 50, 0x2dc898 68 (`m_pCatchEm`).
- 0x2dd270 to 0x2dd9f0: 11 near-copies, `m_MutekiTime = 30`, a state of the enemy, `SetActive(pEm, false)`, `player->setCatched(pEm, n)`; 0x2dcd50 (1,312) chooses among them by `field_0x564`.
- 0x2db7e0: 1 when the player is near a place or looks at it. 0x2db8b8 and 0x2db978: an item is picked up.
- Loops over `scrArray` and `objbaseArray` fail in the draft on `M_start` / `M_finish`: `for (cObj **p = scrArray.m_pList->begin(); ...)`. The layer is `field_0x2fd`; the color goes into `m_Color` and `objScroll::m_BaseColor`.
- `Turn_dest`, `Turn_dest_dir`, `Dest_ck`, `Turn_dest_Y` (66 to 79%) repeat the same tests: `absF` of `turn.h` and inline functions for the angle and the limit.
- `GetEm00CharIndex` (2,784) is a `switch` in a `switch`; the draft puts cases together wrongly.
- Whether it is one file is open: angles, layers of the scenery, buttons and enemies follow each other.

# What `objScroll` showed

- `bitCkTop(&x, no)` gives `lbu; dsrl 7` for the top bit of a byte, `dsrl n; andi 1` for low bits and `and` with `lui` for high ones: the bits of `MESH_INFO::m_Flag` are asked for by their number from the top.
- `if (isNotZero(u, v))` with `const f32 &` parameters and a `bool` result: `andi 0xff` on both ways.
- Statements before `sqrtf` in an inline function of their own line give the `nop; nop` (`cVec::magnitudeXZ`).
- Functions defined `inline` at the end of the file stand behind the type function and are not inlined before it.
- `Sys.m_FrameNo` stays `int` (`cModel` needs the sign); the scenery uses it as `u32`.
