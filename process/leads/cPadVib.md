# `cCollisionShape`, `cCollisionUtils`, `cPadVib`, `iopload` (0x2bb040 to 0x2be550)

- The former unit `cPadVib` is four files. `iopload` (0x2bdff8) has its name from its own message, begins its literals with "bad_alloc" and holds `g_ps2` (`classPAD_WORK`, size 0x500; `m_pIrx` at 0x4C0 is the file with the drivers).
  The border between `cCollisionShape` and `cCollisionUtils` is a guess. 0x5e8080 (0x60 bytes of .bss, nobody uses them) is counted to `cCollisionUtils`.
- `cCollisionUtils` is complete (`cCollisionUtils.md`).
- `cEventVib`: the member `m_Power` goes to `cPadVib::setSeq` as `speed` (frames for each frame of the game): the name is wrong there.
- `m_IsOn` is `bool : 1` (a test reads one byte, a store the whole word). Parked with notes: `loadModule`, `cCollisionUserData::set`.
