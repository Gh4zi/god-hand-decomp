# cOmSub (0x1c3f38 to 0x1c7d98, `src/cOmSub.cpp`)

- A file of its own between `cOmSetParam` and `cOmThrow`: its table of ways to move is at 0x429d80, the `.rodata` of `cOmThrow` begins at 0x429dc0 with "bad_alloc".
- `m_Type` chooses `move1` (faster, evenly, slower), `move2` (does nothing), `move3` (falls and jumps up again); they return 1 while it moves. Names and members are in the header.
- Every function has been written; what does not match is in `process/parked/cOmSub/`. Most of it (`move1` 8,064 bytes, `move3` 2,380, `setStartPos` and `setEndPos` 1,224 each)
  waits for one thing: the right form of the inline functions `addPos`, `addAng`, `moveAngTo` (text and findings in `setStartPos__6cOmSub.cpp`). Begin there; the others follow.
- `cOmSetParam` (`checkData`, 96 bytes, and `setOmData`, 636 bytes): source file made, not begun. The file of a room: "OMS", the number of records at 0x4 (0 = refused),
  a version at 0x8 (below 2: the records begin at 0xC and have no names, else at 0x10), records `OM_SET_DATA`. All the functions that `setOmData` calls have names.
