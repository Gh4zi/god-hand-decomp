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
