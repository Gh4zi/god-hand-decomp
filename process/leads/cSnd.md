# `cSnd` (0x2c9c88), `cSe`, `cSeData`

- The file begins its `.data` at 0x3c2fb8 (15 rows of enemy numbers that end with 0x2FF, then at 0x3c30c0 the pointers to them); its `.bss` at 0x5fee00
  with `Snd` itself (0x1F0), then `cSeData` [52] 0x5feff0, `cBgmData` [2] 0x5ffcf0, `cSe` [64] 0x5ffd80, `cBgm` [16] 0x601180, the work of ADXF 0x601f80 (0x668, aligned to 64).
- `.rodata`: `SEH` and `BMH` stand in front of `SndEfxTbl`, so they come from inline functions of the class, whose bodies stand in this file, not in `cSnd.h` (other files have no such texts); `SndEfxTbl` (0x44ccc0) is 4 lines of 2 effects of 6 `short`, the two ends of their memory at 0x44ce40.
- `GetSeData` and `GetSe` stand behind the start function of the file (0x2cc3b8, written by the compiler): inline functions whose body comes after their use.
- `cSnd::m_SuspendFlag`: 0x100000 the demo of the death, 0x400000 until the room starts, 0x800000 while the room ends, 0x4000000 sounds are stopped.
- `isLevelSet` of `src/cBgm.cpp`: not begun, both FAKE marks are open. In this file only `InitRoom` writes `m_LevelBlk`, `m_LevelNo` (-1, -2); next: the users in `cSnd_2` (0x2d22f0, 0x2d2cf0).
- `src/cSnd.cpp` defines the rows of enemy numbers and `Snd` with its four arrays; `SndEfxTbl`, `SndEfxEnd` (`.rodata`) are only declared: values in the first lines above, write them when the file closes.
- `cSescr` (`include/cSescr.h`), `cSpuHeap` (0x2cd638 on, `include/cSpuHeap.h`, names are guesses), `SubScr` (0x3bd930, first member a pointer, `include/cSubScr.h`): only what this file proves.
- `m_ListenerPos` is a `sceVu0FVECTOR`: 16 bytes are copied at once (`memcpy` gives lq, sq). Open: `InitDriver`, `InitAdx`, `InitRoom`, `SeDataLoad(eObjId)`, `EmSeCheck`, `GetEmDataNo`, `SeDataLoadCk`, `SeFadeOutBlk`, `SearchSe`, `SearchDataNo` (`process/parked/cSnd/`).

## `cSnd_2` (0x2d0500 on)

- `BGM_TBL` (`m_pBgmTbl`) has a line for each kind of room. The music of a room: 0x3c3138, 176 lines of 0x18 bytes: the room (`u16`), then five numbers of pieces, one for each `eBgmState` (0 to 4, so `eBgmState` lacks a value 4); 0x3c3120 is one more line, filled by `func_002D0B88` for a room that is not in the table.
- `m_pBgmHead` ("BMH", version 1.3 at 0x4, number at 0x8, a time at 0xC): entries of 0x6C bytes from 0x40 on, each begins with an area that has `HitCheck(pos, 1)` (`cSceAtManager.h`), then number 0x28, bit 0x1 of the byte 0x29 on, the values 0x2C to 0x54, state 0x5C, kind 0x68. `func_002D22F0` walks over them.
- 0x2d2dc8 to 0x2d3190 are the methods of a queue of 16 `cSndTransfer` (the one in work 0x0, the work 0x40, the last number 0xC40, aligned to 64) at `SpuHeapRoom` + 0x3A0; 0x2d31b0 and 0x2d31e0 are written by the compiler for that object. `src/cSeData.cpp` declares three of them by hand: give them the class together.
- `draft.py --unit cSnd_2` gives nearly right text for the rest; `cBgm::GetUser(no)` in place of `m_User[no]`, `GetBlk()` in place of `m_BlkAfsNo - 0x80`. `cBgm::ClearFlag(x)` in place of `m_Flag &= ~x` (decided `BgmEvAllSignal`, so try it in `BgmEventStop`).
