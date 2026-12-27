# `setScrollFlagScrollLayer` (0x2da038, 74 functions, 18,576 bytes)

65 of 74 stand in `src/`; eight are in `process/parked/setScrollFlagScrollLayer/` with what is stuck; `hitCkBox` (0x2dace8) is not begun (it is `hitCkCylinder` with a box).
- An angle without its sign: `diff = f(..); diff = absV(diff);` with `const f32 &` and two `return`s. In `Turn_dest_dir` only a copy (`f32 a = ang; a = absAng(a);`) matches.
- `slti; xori; beqz` for a number in a range: an inline `id >= min` with a `bool` result inside of the inline function (`isIdIn`), not `isIdInRange`.
- A test for the player (`IS_ACT_ENABLE`) is a macro: an inline function keeps its result in a register.
- `return 0` behind the good case (`if (dist < range) { ..; return 1; } return 0;`) gives the `bc1fl` with `$v0 = 0`.
- `getFloorHeight` never looks at `pos` for the line: `from` and `to` stay {0, 0, 0, 1}. That is the game's own mistake.
- Names with a number (`actCatched28`, `SetAction68`): the state of the player or of `pl00::setCatched`; better ones when these states are understood.
- Whether it is one file is open: angles, layers of the scenery, buttons and enemies follow each other.

# `main` (0x30ac40, 27 functions): not in `src/` yet

The first draft of `--unit main` gave a text of 1,854 lines, the scores were never read.

# What `objScroll` showed

- `bitCkTop(&x, no)` gives `lbu; dsrl 7` for the top bit of a byte, `dsrl n; andi 1` for low bits and `and` with `lui` for high ones: the bits of `MESH_INFO::m_Flag` are asked for by their number from the top.
- `if (isNotZero(u, v))` with `const f32 &` parameters and a `bool` result: `andi 0xff` on both ways.
- Statements before `sqrtf` in an inline function of their own line give the `nop; nop` (`cVec::magnitudeXZ`).
- Functions defined `inline` at the end of the file stand behind the type function and are not inlined before it.
- `Sys.m_FrameNo` stays `int` (`cModel` needs the sign); the scenery uses it as `u32`.
