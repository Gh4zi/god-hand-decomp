# emCloth (0x2de980 to 0x2e0ad8)

- `func_002DF950` (4,452 bytes) with 0x2df938 and 0x2e0ab8 is the start of the file: it fills static tables of `CLOTH_COLLISION` (`emCloth.h`: type, two joints, rate, radius, two offsets). Write the tables as
  data with constructors in the order of the stores; 0x2df938 and 0x2e0ab8 then come by themselves (names `__static_initialization_and_destruction_0$emCloth`, `_GLOBAL_$I$src_emCloth.cpp`, like in `HideModelMgr.csv`).
- `EmClothInit`: one `CLOTH_INFO` for each kind of enemy (0x270 to 0x274 and others), a `switch` over the id. `draft.py --unit emCloth` gives a readable first text. `EmClothMove`: `process/parked/emCloth/`.
