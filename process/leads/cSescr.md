# Data that is missing: `cSescr`, `dbClass`, `effEvent`, `file_30eee8`, `file_2cd638`

All functions match and all data that is written is equal; `INCLUDE_DATA` stands in them because their `.rodata` is too short: literals of headers or of removed functions.
`file_2cd638` none of 0x10 bytes (0x44cf10; its `.bss` is 0x602f80, not yet in `sections.csv`), `cSescr` 0x850 of 0x860 bytes, `effEvent` 0x40 of 0x48, `dbClass` 0x28 of 0xD8, `file_30eee8` 0x20 of 0x118. Look at the first bytes of each (0x44c3f0, 0x44f918, 0x44d2d8, 0x4509f0) and find the `#include`.
