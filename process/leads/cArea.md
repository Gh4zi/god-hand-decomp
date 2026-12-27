# `cArea` (0x1f7d48): 18 of 30 functions are in the build

- All that is left is code of the vector unit or written as a whole in assembly: `Adjust_theta`, `Adjust_theta_vec`, `capVu0...` but `capVu0Acos` (`asm_conv_review.md`, `asm_vec.md`).
- `copyRot(cMatrix &, const cMatrix &)`, the first three rows, is an inline function: with the three calls written out the compiler keeps the address of the matrix in a register.
