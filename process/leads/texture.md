# `texture` (0x1506f0 to 0x152448): the vector functions are done, the 17 functions of `cVram` not begun in `src/`

`draft.py --unit texture --raw` gives a readable text of all. What was read from it (names are ours, GUESS):
- `cVram` (variable `cVram_work`, 0x4664a0; `include/texture.h` has only two members yet). 0x00 number of files that stay, 0x04 u8 the next number in `TexWork`, 0x08 tbp (0x2600 at first), 0x0C number of palettes, 0x34 / 0x38 0x2800 / 0x1C20,
  0x3C transfers of this frame, 0x40 `TRANS m_Trans[0x280][2]` (second index `Sys.m_FrameNo & 1`, 0xC0 bytes each), 0x3C040 `ENTRY m_Entry[3][150]` {const void *pFile (-1: free), int tbp, int cbp, int no}, searched from the last one downwards,
  0x3DC60 three times {tbp, cbp, ?} (0xC bytes): normal, screen parts ("COKPIT"), "ALPHA"; 0x3DC88 `m_Tex0[450][2]` (a class with a constructor, 0x2d5070), 0x3F8A8 u16 textures of this frame, 0x3F8AA u8 transfers of pictures, 0x3F8AB u8 of palettes.
  `load`: type 0 uses table 0, type 2 table 1, type 1 table 2.
- `TRANS`: 0x00 tag NEXT (0x20000000) with qwc 6 (5 for a pack) and the address of 0x70, 0x08 FLUSH, 0x0C DIRECT; 0x10 GIF tag; 0x20 BITBLTBUF, 0x30 TRXPOS, 0x40 TRXREG, 0x50 TRXDIR, 0x60 GIF tag of an image, 0x70 tag REF with DIRECT,
  0x80 tag END with DIRECT 2, 0x90 GIF tag, 0xA0 TEXFLUSH (0xFF). `roomInit` fills what never changes, for both frames, written out twice (an inline function of `TRANS`?), from the last one downwards.
- 0x1508f8 constructor of `cVram`; 0x1523f8 and 0x152428 are made by the compiler for `cVram cVram_work;`. 0x150aa8 prints the state ("TexObj num:%d/%d") and empties the tables for a new frame. 0x150c10 loads a file that stays: kind 0 `Tim2Load`, 1 `TexPackLoad` and
  `TexPackSend`, if 0x150d78 (looks for the pack in `TexWork`, 256 places though there are 250) gives -1.
- 0x151630 kind of a file: 'T' and [3] == '3': 1 if [5] is 6, else 0; [3] == '2': 0; "TM": 3; else 2 (`TEX_PACK`). `load` hands them to 0x151990 (0, TIM2), 0x151cc0 (1, TIM2 with a picture that goes over as 32 bits), 0x151688 (2), 0x151fa0 (3).
- Kind 3: 0x04 number, 0x0C size of the picture, 0x10 offsets of the TIM2 headers, behind them (aligned to 8) a u64 name for each: 0x152340 gives the number for a name, 0x1522c0 the picture of a number.
- 0x150f68 (picture as it is), 0x151168 (as 32 bits), 0x150dc8 (transfer of a pack) make a `TRANS` and put it into `OtManager`: layer 0 and 3 (list 1, 14), 2 (list 6, 8), 1 (list 1, 2).
- 0x41ed68, 0x41ed80, 0x41ed98: the kind of pixels for `ImageType` - 1, one table in each of the three functions.
