# CustomIDWork

- All C++ but `setLightMatrix`; all types are in `worldLight.h`.
- **Row of four floats copied as a loop that counts 3, 2, 1, 0 to -1:** `color.m[3] = v;` (an array assigned to an array, `f32[4]`). The compiler copies the arrays of a class in the same way.
- Four bytes copied by `lwl; lwr; swl; swr` between members of an aligned class: an inline with `u8 *` around `memcpy(.., 4)`; `memcpy` on the members gives `lw; sw`. 0x70 bytes by `lq; sq`: `memcpy` of a whole `LIGHT_DATA_TBL`, `=` copies member by member.
- `LIGHT_WORK::operator=` is written out in the source: one that the compiler writes itself stands behind its first user, the game has it in front.
- `setLightMatrix` (0x2d7e50; it matches with one block, `process/parked/CustomIDWork/setLightMatrix.cpp`, decision open) ends with the four rows held between 0 and 1 by `vmaxx`, `vminiw` (1.0f through `mfc1; qmtc2.ni`): no helper in `include/` has these instructions, so it stays assembly. The rest of it is `sceVu0NormalLightMatrix` and five array copies (`color.m[0] = m_LightColor[0].v`, ...).
- Two registers for one constant of two widths (0xFF, 1) is the cause behind four of the parked ones: solve `Light_curent_set2` first.
- `setLightMatrix` (0x2d7e50) ends with the four rows held between 0 and 1 by `vmaxx`, `vminiw` (1.0f through `mfc1; qmtc2.ni`): no helper in `include/` has these instructions, so it stays assembly. The rest of it is `sceVu0NormalLightMatrix` and five array copies (`color.m[0] = m_LightColor[0].v`, ...).
- 0xFF of the test and of the store in two registers (`Light_curent_set`, `Light_curent_set2`, `setCurrentColor`): `setType(const int &type)`. With a compiler that does not join constants of two widths the plain store matches too (`compiler.md`).
