# `cCollisionShape`, `cCollisionUtils`, `cPadVib`, `iopload` (0x2bb040 to 0x2be550)

- The former unit `cPadVib` is four files. `iopload` (0x2bdff8) has its name from its own message, begins its literals with "bad_alloc" and holds `g_ps2` (`classPAD_WORK`, size 0x500; `m_pIrx` at 0x4C0 is the file with the drivers).
  The border between `cCollisionShape` and `cCollisionUtils` is a guess. 0x5e8080 (0x60 bytes of .bss, nobody uses them) is counted to `cCollisionUtils`.
- `cCollisionUtils`: 3 of 27 functions are written. All signatures are in `cCollisionUnit.h`; `draft.py --unit cCollisionUtils` drafts all but `checkBoxBox`.
  `checkSphereCapsule` (0x2bb488) first: 0x2bcd58 is 0.98 and 0x2bc470 0.86 like it. It calls `MtxGetTrans`, `sceVu0ApplyMatrix`, `magnitude()` and `LengthPositionToGivenLine` (`motion_math.h`);
  `getFootOnLine` in `src/motion_math.cpp` is the nearest finished function (vector scaled, added and subtracted).
  0x2bb868, 0x2bc0f8 and 0x2bc950 are static helpers: a point against a box, two lines, a line against a box. 0x3c2608 (.data): six faces of three corners each.
- `cEventVib`: the member `m_Power` goes to `cPadVib::setSeq` as `speed` (frames for each frame of the game): the name is wrong there.
- Parked with notes: `moveCk`, `loadModule`, `cCollisionUserData::set`.
