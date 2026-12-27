# The cameras (`obb`, `cAreaCamManager`, `cCamera`, `cCamManager`, `cMotCamera`, `cPartsCamera`, `cPlCamera`)

- The old unit `cCamera` was three files: `obb` (shapes, 0x135348), `cAreaCamManager` (0x137a48) and `cCamera` (0x1380a8); the end of `cMotCamera` is `cPartsCamera` (0x1398d0: the type function of
  `cMotCamera` stands in front of it, its table has no "bad_alloc"). `CamManager` (0x463050) belongs to `cCamManager`.
- The address of a matrix on the stack that the game makes anew for each call: every use goes through an inline function that takes the matrix by reference and hands on `mtx.m`
  (`MtxInitUnit`, `MtxRotVec`, `MtxMul`, `*=` of `cVec`). One call with the matrix itself is enough to keep the address in a register. All four functions with this sign match.
- A store to `this + offset` where ours goes through the register of a parameter: `mtx.at(2, 2)`. `-g`: an inline function on one line gives no `nop; nop` in front of its `div.s`, one on three lines does.
- What worked: the matrix declared in front of the vectors when it lies at sp+0; `CamWork()` for each access to the pointer; `m_Normal.m_Offset.x = ...` member by member, `m_Now = m_Normal` as a whole;
  a struct read from an address without alignment: `memcpy(&m_Head, (u8 *)data, sizeof(m_Head))`; tables of member functions with the type of the base class `cCamera`.
- `cPlCamera`: four `SET_PL_CAM_ZOOM_OUT_PARAM` (0x3F0 now, 0x430 normal, 0x470 through the eyes, 0x4B0). `m_Mode` 1: step 0 goes to the eyes, step 1 looks around with the stick.
- `cPlCamera` is complete.
- Open in `obb`: all 12 functions.
- `pCamWork` (0x5caff0) is not defined in `cCamManager`: its .bss holds only `CamManager`. Its file is open.
