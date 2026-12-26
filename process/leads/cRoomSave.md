# cRoomSave (0x2be968 to 0x2bf874)

- Only `loadWait__9cSaveLoad` is open (process/parked/cRoomSave).
- `loadWait` 95.45%: only `$v0` and `$v1` of the two constants are exchanged; also excluded: an inline function around the arm, a local for the mode.
- `.data` of the file is the pointer `SaveLoad` (0x3c2648); `.bss`: `g_RoomSave`, seven `ROOM_SAVE` (0x5e9cb8), the `cSaveLoad` (0x5f38f0).
- `Sys.h`: `m_Flag594` is now `m_Flag58c[2]`, `m_StopFlag` an array of two words (`memset` and `memcpy` of 8 bytes at `Sys` + 0x5d8), `m_NextPos`, `m_NextAngY`, `m_NextRoomNo`.
- Arrays of flags: `bitCk`, `bitOn`, `bitOff` with a `u32 *` in `bit.h`; the test and the change both go over the address of the first word (`lui`, `addiu`, `lw 4(..)`).
- A copy of `Sys.m_StopFlag2` into a member is `memcpy(&a, &b, 4)`: with a plain assignment the address of `Sys` is loaded into a register first.
- `EM_SET` = the rows of the file with the enemies of a room ("EMS"), 0x40 bytes; 0x294b98 gives them to `cRoomSave::initEm`.
