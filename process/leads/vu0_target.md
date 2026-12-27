# `include/vu0.h`: the operations in place also read their target

`vu0AddVectorXYZ`, `vu0SubVectorXYZ`, `vu0ScaleVectorXYZ`, `vu0AddScalarXYZ`, `vu0SubScalarXYZ`, `vu0MulVectorXYZ` load `d`, change it and store it, but name it only as an output: `: "=m"(d)`.
Right is `: "+m"(d)` in all six; the instructions stay the same. The file is protected in `tools/land.sh`: the main session decides and lands it.

- Effect: the address of the target counts twice for the registers. In `cOmSub::move1` the base of the temporaries needs a priority over 559; it has 392 with `"=m"`, about 579 (calculated) with `"+m"`.
- Full check with the change (all six and `move1`, before `cOm60` and `cOl21` were put in): `VERIFY PASS - files: 82 of 82 identical`.
- New matches, as parked: `cOmSub::move1` (8,064 bytes), `cOm60::R0_move`, `cOl21::R0_move`, `ObbGetNearestPos` (`src/obb.cpp`, was 79.6%).
- `retry_parked.py` over all 319 versions found no others; 101 of them gave no result (they do not compile alone), so these are not judged.
- Not enough: `"m"(d)` as an input beside `"=m"(d)` makes the code worse.
