# mtx, mtx_scale, cArea, motion_math

## Decision open: the operands of `vu0UnitMatrix()` (include/vu0.h)
The helper writes four rows through a pointer and does not say so (`: : "r"(d)`, no clobber). `MtxInitRotVec` (0x147728) shows the difference:
| operands | MtxInitRotVec |
| --- | --- |
| as it is | 95.83%, one register copy too many |
| `: : "r"(d) : "memory"` | match |
| `"=m"(matrix) : "r"(d)` | match |
Tested in a copy of the helper inside of this one function. Not tested: `MtxInitRotY`, `MtxInitRotZ`, `MtxInitScaleVec`, `MtxInitScale2D` (they match with the present form) with the changed one.
No instruction changes. Afterwards `process/parked/mtx/MtxInitRotVec__FR7cMatrixRC4cVecUc.cpp` goes in as it is.

## Written by hand as a whole: they stay INCLUDE_ASM
Fixed registers, vector instructions that the compiler does not have, no saved register, no scheduling:
`Adjust_theta` (`add` instead of `addu`), `Adjust_theta_vec`, `capVu0Length`, `capVu0LengthSq`, `capVu0LengthAB`, `capVu0MagnitudeXZ`, `capVu0MagnitudeSqXZ`, `capVu0AddVectorXYZ`, `capVu0ApplyMatrixXYZ`.
Mixed, compiler and vector code in one function, not tried: `MtxInverse` (its test of the determinant, and `setUnit` for 0), `capVu0Atan2` (the tests before and after the block), `capVu0Sin`, `capVu0Cos`, `capVu0SinCos` (a compiled test for the sign, then one block with fixed registers).

## Found
- `mesh` (0x148358 on): the class `MESH` and its pool, 17 of 21 functions; four parked in `process/parked/mesh/`. Its .data has behind the table of blending a table of 256 bytes at 0x3bd758 that `classCFILTER_TAG` uses (order of the colours of a palette).
  The wrappers of its data pointers (`cMeshData`, `cMeshPart`) have a destructor of their own: that keeps the pointers on the stack.
- `VecCopy`, `VecSet`, `VecAdd`, `VecSub`, `VecMul` (0x1506f0 to 0x1507f7) stand in `texture`; they are declared in `vec.h`.
- `cBoundingBox` is a center and half of the size, set from the lower and upper corner.
- A quotient inside of an inline function has `nop; nop` in front of the first `div.s` only if it is put into a local there.
- `motion_math` is written but for: `LengthPositionToGivenLine`, `MtxInterpolate` (parked, near), `RoundFloat` (`asm_trunc.md`). `UnitMatrix` is a global matrix, copied from a table by the static constructor.
- `motion_math` is written but for: `LengthPositionToGivenLine`, `MtxInterpolate` (parked, near), `RoundFloat` (`asm_trunc.md`).
  By hand as a whole, they stay INCLUDE_ASM: unpackF16 (`add` instead of `addu`), unpackF16x4 (four numbers at once, `psllw`, `pand`, `por`); both unpack numbers of 16 bits like `F16toF32`.
- `isInsideQuad` returns `int`: with `bool`, `cArea::hitCheckQuad` falls from a match to 96%.
- `a.magnitude()` on a local is expanded in place and is not the same as `capVu0Length(a)`: `GetDistCalcPointSegment` matches only with the first.
- `motion_math`: the leftover 27bd0020 at 0x157560 stands behind `_GLOBAL_$I$`, where no function of this file can be: probably the first, removed function of `Quaternion` (see `Quaternion.md`); then that file starts at 0x157560. Not tested.
- Open: the scaled `cArea::hitCheckQuad` (parked at 93.01%), `cArea` from 0x1f8ad8 on (not started), `LengthPositionToGivenLine` and `MtxInterpolate`. In `LengthPositionToGivenLine` the sum under the root written in one or two statements,
  as reference or with the lengths swapped gives no better result.

## Functions that are as a whole assembly: study of 31 December 2026, waits for a second agent

Own scan of the open functions of main and of all functions of the 81 modules for `add`, `sub`, `addi`, `cop0`, instructions of 128 bits and of the vector unit outside of the blocks that are allowed: **the modules have none**. In the code of the game `add` stands only in
`Adjust_theta` and `unpackF16`; the compiler has the text `addu` and no `add`.

| functions | verdict |
| --- | --- |
| `Adjust_theta`, `Adjust_theta_vec`, `capVu0Length`, `LengthSq`, `LengthAB`, `MagnitudeXZ`, `MagnitudeSqXZ`, `AddVectorXYZ`, `ApplyMatrixXYZ` (`cArea`, 9) | **holds**: only `$t0` to `$t5` or `$v0`, `$vf4` up; `add` or the vector unit from the first to the last instruction |
| `capVu0Sin`, `capVu0Cos`, `capVu0SinCos` (3) | **holds, nearly certain**: also the test for the sign is by hand (`j` over the other half with an empty slot where the compiler writes `b`, a flag in `$a3`, no slot filled) |
| `unpackF16`, `unpackF16x4` (`motion_math`) | **holds**: `add`; `paddw`, `pand`, `por` on four numbers at once |
| 0x2a38e8, 0x2a3930 (`classCFILTER_TAG`, 72 and 56 bytes), 0x133948 (32, `asm_minmax.md`) | **holds** by the instructions (`vclipw`, `vmini`, `vmax`): new in this list; the second uses `$vf4` to `$vf7` that the first has loaded, which C++ cannot say |
| `WaitDma` (`asm_waitdma.md`) | the same kind |
| `capVu0Atan2` (436) | **does not hold**: compiled code (branches with filled slots, `bc1tl`) around one block from `mfc1 $t0, $f2` (0x1f824c) to `mtc1 $t0, $f1` (0x1f82c4). C++ with one helper, a single place: not written yet |
| `MtxInverse` (356) | **does not hold**: the determinant (0x147568 to 0x1475dc) and `setUnit()` are compiled; one block from `mfc1 $t0, $f0` (0x14760c) to the last `sq` (0x1476c0), a single place: not written yet |
| 0x2d7e50 (`CustomIDWork`, 436) | **does not hold** as a whole: compiled, with one block at 0x2d7fa0 (a clip); not looked at closely |

C++ compiled: `Adjust_theta` 5 forms, best 9.5%; `unpackF16` 1 form, 11.8%. The others were not tried: the compiler has no instruction of the vector unit for them.

### Second review (31 December 2026, a fresh agent that tried to refute it)

Own scan of all functions of the game for instructions of coprocessors 0 and 2 and of 128 bits outside of the known helpers: no function is missing in the list. What decides, function by function:
| functions | verdict |
| --- | --- |
| `Adjust_theta` | **stands**: `add`, `$t0` to `$t2`; C++ 9.5% (3 more forms) |
| `Adjust_theta_vec`, `capVu0Length`, `LengthSq`, `LengthAB`, `MagnitudeXZ`, `MagnitudeSqXZ`, `AddVectorXYZ`, `ApplyMatrixXYZ` | **stands**: the vector unit from the first instruction to the last, the compiler adds the return only |
| `capVu0Sin`, `capVu0Cos`, `capVu0SinCos` | **stands, now certain**: they hold the only three `j` inside of a function in the whole game, main and 81 modules (the compiler writes `b`). Its own code for the test for the sign, 5 forms, fills the slots of both branches and loads pi / 2 in each half; the game does neither |
| 0x2a38e8, 0x2a3930, 0x133948 | **stands**; 0x2a3930 reads `$vf4` to `$vf7` that only 0x2a38e8 has loaded |
| `unpackF16` | **stands with a correction**: it matches as a C++ function around one block of 14 instructions that uses up `$4` to `$7`; the copy in front is the compiler's. The parameter is `u32`, not `u16` as in `motion_math.h` (94.1%). C++ 11.8% (3 more forms), also with only the `add` in assembly |
| `unpackF16x4` | **stands with a correction**: the same, 20 of 20, 14 in the block; the two copies and the address of the table are the compiler's. The compiler does have functions for four numbers at once (`__builtin_pand`, `por`, `paddw`, `psllw`); 3 forms with them do not even assemble: `psllw` gets its count in a register, which the instruction does not have |
| `capVu0Atan2` | **not whole, proven**: MATCH (109 of 109) as C++ around one block of 31 instructions |
| `MtxInverse` | **not whole, proven**: MATCH (89 of 89) as C++ with `setUnit()` and one block of 46 instructions |
| 0x2d7e50, `cWorldLight::setLightMatrix` | **not whole, proven**: MATCH (109 of 109) as C++ around one block of 19 instructions, the four rows held between 0 and 1 |

Drafts: `process/parked/cArea/capVu0Atan2__Fff.cpp`, `mtx/MtxInverse__...cpp`, `CustomIDWork/setLightMatrix.cpp`, `motion_math/unpackF16__FUi.cpp`, `unpackF16x4__...cpp`.
Conditions for the 17: 1 **holds** by the instructions, 2 **holds**, 3 **not refuted**, 4 does not apply to a whole function. For the three blocks (`vu0Atan`, `vu0Inverse`, `vu0ClampMatrix`): 1 only by the instructions, each has a single place;
2 and 4 **hold**; 3 **open**: they are new, and nobody but their finder has looked at them.

### In the source (31 December 2026)
The 17 functions and `WaitDma` stand in the source as one block each: 9 in `config/vector_functions.csv`, 9 in the list `WHOLE` of `tools/check_rules.py` (they name a table, or have less than 85% vector code). `progress.py` counts the 18 apart.
A jump to a number (`j 1f`) leaves an undefined name in the object with this assembler: the label needs a name (`$LSin`). `.data` from 0x3bd910 on belongs to `Quaternion` (the labels of 0x158328), not to `motion_math`.

## The three blocks inside of C++: second review (31 December 2026, a fresh agent that tried to refute them)

All three matches repeated. No instruction of the blocks is among the texts of the compiler but `lqc2`, `sqc2`, `qmtc2`, `qmfc2`, and it has no built-in function for `pextlw`, `pcpyud` or a minimum. No operation of `vec.h` stands in them. Scores in percent:
| `vu0Atan` in `capVu0Atan2` | | `vu0Inverse` in `MtxInverse` | | `vu0ClampMatrix` in `setLightMatrix` | |
| --- | --- | --- | --- | --- | --- |
| **the block**; also without the clobbers | MATCH | **the block**; also without the clobbers, not volatile | MATCH | **the block**; also without the clobber, not volatile, with `"memory"` | MATCH |
| the three loads of the table in a block of their own | 98.2 | the move of the determinant left to the compiler | 97.8 | the move of 1.0f left to the compiler | 98.2 |
| the result, the numbers, both moved by the compiler | 97.3; 96.3; 93.6 | the turned rows in a second block | 89.9 | without the factor 1.0f | 94.5 |
| the sum and the difference in C++ | 95.4 | `1.0f / det` in C++ | 89.1 | `color.row(3) *= 1.0f`, then a block without it | 92.7 |
| not volatile | 91.7 | turned by `sceVu0TransposeMatrix`; in C++ | 77.5; 72.9 | the factor in a block of its own | 88.2 |
| the quotient in C++ | 90.8 | `sceVu0InversMatrix` | 42.7 | one block for each row: loop; four calls | 84.4; 75.5 |
| all in C++ | 59.6 | all in C++ with `cVec::cross` and `dot` | 7.5 | all in C++ | 77.4 |

| condition | `vu0Atan` (31) | `vu0Inverse` (46) | `vu0ClampMatrix` (19) |
| --- | --- | --- | --- |
| 1 the game shows it | **holds** by the instructions, one place | the same | the same |
| 2 C++ was tried | **holds** | **holds** | **holds** |
| 3 a second agent | **not refuted** | **not refuted** | **not refuted** |
| 4 nothing more inside | **holds** | **holds** | **holds, one point open**: 1.0f loaded inside of the block (`li.s $f0, 1.0`) matches too, so whether it is a parameter cannot be seen; outside is the smaller text |

What speaks against them: each has a single place, so its borders are read from one function only. Where a part was moved out, the registers show that it was inside (`$t0`, `$t1` for the moves, which the compiler never takes there).
In the draft of `setLightMatrix` the fifth parameter is `cVec &`; with `const cVec &` (as in the given name) `light.m[3] = last.v` does not compile: settle this before it goes in. Not added: the main session decides.

### In the source (31 December 2026)
Allowed by the main session, landed: `vu0Atan`, `vu0Inverse`, `vu0ClampMatrix` in `include/vu0.h`. The texts are the reviewed ones without a list of clobbers (`$8` to `$15` are overwritten and not declared: with and without the list the code is the same).
A new user of one of the three has to look at this first. `vu0ClampMatrix` has 1.0f as a parameter, loaded by the compiler and moved inside.
The fifth parameter of `setLightMatrix` is `cVec &`: the compiler refuses `light.m[3] = rate.v` from a `const cVec &`, and both callers hand over a plain local. The table of `capVu0Atan2` is a `static const` inside of it (at the top of the file it comes behind that of `cBoundingBox`).
