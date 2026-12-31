# `Cloth` (0x2ad238 to 0x2ae390)

Not begun; `include/Cloth.h` has the types, the unit has no `src/Cloth.cpp` yet (`newunit.py Cloth`). What `draft.py --unit Cloth` shows:
- `func_002AD748`, `func_002ADC70`, `func_002ADF50`, `func_002AE1C8` are methods called by `move`: declare them in `Cloth.h` first, then the drafts compile further (two of nine do now).
- `move` stands at 65% untouched. `CLOTH_SPRING::field_0x08` (0x10 bytes) needs its members (the length and the constants), taken from `init`.
