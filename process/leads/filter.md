# `classCFILTER_TAG` (0x299320 to 0x2a4970): the filters of the screen

- Packet: `beginGif(eop, regs)`, `addReg(register, value)` for each register, `endGif()`; `flush()` hangs it into the list. All values are the macros of `libgraph.h`, written out with
  `DISPLAY_W / 64` and so on, no shifts by hand; the model is `copySmall`, `blendSmall`. All registers are those of the second context (`_2`).
- A picture is drawn in strips: `for (int i = 0; i < DISPLAY_W / 64; i++)` with SCISSOR `i * 64, i * 64 + 63`, UV, XYZ3, UV, XYZ2. Names of the sizes and places in `display.h`.
- m2c's constants are fields of one macro: TEX0 with `0x27A01F00`: tw 9, psm 0x3A, tbp 0x1F00; `0x25B00000 | 0x800E8C00 << 24`: tw 9, psm 0x1B, cbp 0x1C04, tcc 1, tfx 1, cld 1 (`0x8800`: tcc 0); `0x24200000`: psm 2;
  FRAME with `((0xFFFC << 20) | 0x8000) << 10`: psm 2, mask 0x3FFF;
  `0x0A0000F8` ZBUF (0xF8, 0xA), `-1 << 56` the mask 0xFF000000 of FRAME, `0x80008` a UV of half a point.
- `loadClut`: loops with two counters, `int num = 256; for (int i = 0; num; i++, num--)`.
- **Open, the key to nine filters:** the game keeps the place of the big picture, 0xE00, in a register (`process/parked/classCFILTER_TAG/func_002A0C60*`, with all that is excluded). `u32 frame = 0xE00`, then FRAME with `frame / 32`: the place of the big picture is a variable (in a saved register or on the stack).
- `DISPLAY_TOP`, `DISPLAY_TOPF`, `DISPLAY_SCALE_Y`, `EventConfig` and `cFilter_tag` are defined in this file: 0x2a48a8 is what their initialisers and the constructor of `cFilter_tag` give.
- 0x2a38e8 and 0x2a3930: a matrix by a vector with `vclipw` and `cfc2`, no C++.
- `m_Work.field_0x000`, the filters that are on: 0x2 0x29ac10, 0x8 0x29e8e0, 0x10 0x29e2c0, 0x20 0x29bab8, 0x40 0x29ce70 (red, green and blue by a palette, one after the other), 0x80 0x29da70, 0x100 after-image,
  0x400 0x2a1bf8, 0x4000 0x2a39a8; with 0x1000 most of them are off. `m_Flag`: 1 0x2a0c60, 2 0x2a10e8, 4 0x2a1640.
- 0x2a2ed0 (`CLUT_COLOR_SET_WORK *`, `u32 *pClut`, mode, colour) makes a palette from the points, `sortPoint` first; the places are raised to a power when mode is 1.
- Parked: see `process/parked/classCFILTER_TAG/`. 0x2a0c60 and 0x2a1640 are written as wholes there: the pattern for the others.
- Not begun: `roomInit`, 0x2a2ed0, `Fil_clut_set`, and of the filters 0x299de0, 0x29ce70 (only its last value of `frame / 32` is kept; no other obstacle seen), 0x29da70, 0x29ac10, 0x29bab8, 0x29e2c0, 0x29e8e0, 0x2a10e8, 0x2a1bf8, 0x2a39a8.
- The palettes of the filters: 0x3c1200 (`m_Flag` 4), 0x3c1b00 (`m_Flag` 1), 0x5a0780 (what 0x2a2ed0 makes for 0x29ce70 and 0x2a1bf8), 0x4a6100, 0x4a6500 (0x299de0).
- 0x2a1bf8 first sets `m_Work.field_0x208` (four points; other colours with 0x1000), as `roomInit` does.
