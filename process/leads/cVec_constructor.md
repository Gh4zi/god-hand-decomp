# The constructor `cVec::cVec()` holds its instruction itself

**Decided 27 December 2026: accepted, by the user.** It was put so: `tools/check_rules.py` allows this instruction only in `include/vu0*.h`. Nothing new is added; it only moves one step.

- Change: in `include/vec.h` `cVec() { __asm__ __volatile__("sqc2 $vf0, %0" : "=m"(v)); }` in place of `cVec() { vu0InitVector(v); }` (its only user; `vu0InitVector` then goes),
  and the lines `pl01() {}`, `cEm12() {}`, `cEm53() {}`, `cEm57() {}`, `cEm7a() {}`, `cEm7f() {}` leave their headers. In `check_rules.py` `cVec` joins the listed helpers of `include/vec.h`, like `operator-`.
- Why: a constructor that the compiler makes by itself is taken inline only up to a number of instructions. With a helper inside `cVec()` each vector costs one more, and the constructor of a class with an array of `PEN_INFO`
  and a `CLOTH_INFO` is just over it. The game has it inline in `newObj<pl01>` and its five neighbours, and no leftover of a written constructor behind `__tf4pl01` and the others.
- Measured with the whole build: all files identical, 219 of 219 in `dbObj`, and the six wrong leftovers are gone (only that of `pl00` is left).
- Excluded: a written constructor of `PEN_INFO` or `CLOTH_INFO`, the helper with a pointer, with a `cVec &` or with `register`: `jal __4pl01` stays.
