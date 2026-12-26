# `cPadVib` (0x2bb040 to 0x2be550, 12,420 bytes): nothing written yet, only read

- The unit holds three subjects: `cCollisionUserData` with `cCollisionShape` (0x2bb040 on), `cCollisionUtils`, `cPadVib` (up to 0x2be550). The borders in `config/units.csv` and `config/sections.csv` are not corrected yet.
  Literals: 0x44bf80 is the table and the type name of `cCollisionShape`, "bad_alloc" at 0x44bff8 begins another block (so at least two files). Not checked where the code of that second file begins.
  The order of the functions disagrees with `DogRace.md`: `systemInit__7cPadVib` stands directly in front of 0x2bdbd0, `setSeq` and `stopSeq` in front of 0x2bdff8. So look at 0x2bda20 to 0x2bdf80 before setting the borders given there.
- The classes `cCollisionShape`, `cCollisionUserData` and `cCollisionUtils` are complete in `cCollisionUnit.h`, with the parameters of all tests; no new header is needed for them.
- `draft.py --unit cPadVib` stops with "`cVec' was not declared" in `build/draft/cPadVib.h`. Next try: `#include "cCollisionUnit.h"` in the source in front of `cPadVib.h`, or a header of its own after the split.
- `checkSphereCapsule` (0x2bb488) first: 0x2bcd58 is 0.98 and 0x2bc470 0.86 like it. It calls `MtxGetTrans`, `sceVu0ApplyMatrix`, `magnitude()` and `LengthPositionToGivenLine` (`motion_math.h`);
  `getFootOnLine` in `src/motion_math.cpp` is the nearest finished function (vector scaled, added and subtracted).
