# `main` (0x30ac40, 27 functions, 14,664 bytes)

16 functions of the first round stand in `src/main.cpp` with all names, data and variables. Open: seven parked in `process/parked/main/` (each says what is stuck), and
- `VSyncHandler__Fi`, `TimerHandler__Fi`: plain C++ but for `sync; ei` at the end, see `asm_exit_handler.md`;
- `makeDispPacket__Fi` (4,652), `drawScaledPicture__Fv` (2,652): packets, not begun. `process/tools/draft.py --unit main` gives a readable text. Pairs (value, register number) through one pointer, the same strips of 32 or 64 points
  drawn three times: as they are, then moved up and down by `FLICKER_OFS` with the colour `(0x80 - FLICKER_RATE) / 2`. The values are the macros of `libgraph.h`.

What was learned:
- `getSys()` (`Sys.h`), used for a member, makes the address of `Sys` anew (`lui; addiu` and an offset); `Sys.m_X` takes the address of the member itself (`LoadCoreTask`: 53% to a match).
- `bitOn(&Sys.m_Flag584, no)`, `bitCk(&Sys.m_Flag584, no)`, not `|=` and `&`: that gives `lui %hi(Sys+0x584)`. The bits go on in `m_Unknown588` (number 55).
- `VSyncCount`, `DispPacketReady` and `TimerCount` are `volatile`: a store to one never goes into a delay slot, and `VSyncCount >= 0` (always true, it has no sign) leaves a load that nobody uses in `main` and `VSyncHandler`.
- `sceGsDBuffDc` has bit fields now (`disp[0].display.DX += ..`), as `setDispEnv` shows.
- .bss from 0x752AF0 to 0x752C00 has no user; 0x752D3C is only set to 0.
