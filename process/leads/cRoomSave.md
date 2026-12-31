# cRoomSave (0x2be968 to 0x2bf874)

- All functions match. `debugMove` (empty, matches) stands as `INCLUDE_ASM` only until the order in `.bss` is right (the build checks it only for a complete file):
  the game has `g_RoomSave`, `RoomSaveWork`, `SaveLoadWork`; the compiler puts `SaveLoadWork` first, `static` or not, with an `extern` line before or behind the others, defined at the top or at the end.
  The constant of the mode is loaded first where a mode is started: `startMode(const int &mode)` around `setMode`.
- `.data` of the file is the pointer `SaveLoad` (0x3c2648); `.bss`: `g_RoomSave`, seven `ROOM_SAVE` (0x5e9cb8), the `cSaveLoad` (0x5f38f0).
- `Sys.h`: `m_Flag594` is now `m_Flag58c[2]`, `m_StopFlag` an array of two words (`memset` and `memcpy` of 8 bytes at `Sys` + 0x5d8), `m_NextPos`, `m_NextAngY`, `m_NextRoomNo`.
- Arrays of flags: `bitCk`, `bitOn`, `bitOff` with a `u32 *` in `bit.h`; the test and the change both go over the address of the first word (`lui`, `addiu`, `lw 4(..)`).
- A copy of `Sys.m_StopFlag2` into a member is `memcpy(&a, &b, 4)`: with a plain assignment the address of `Sys` is loaded into a register first.
- `EM_SET` = the rows of the file with the enemies of a room ("EMS"), 0x40 bytes; 0x294b98 gives them to `cRoomSave::initEm`.
