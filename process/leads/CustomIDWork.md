- `src/CustomIDWork.cpp` stands with one `INCLUDE_ASM` line per function (64), nothing written yet. The header `cIDParam.h` it needs is complete now: `cIDWork::onFlag`, `offFlag`, `setFlag(bit, isOn)`,
  `isFlag(flag, bit)` of `bit.h`; the bits of `cIDWork::m_Flag` have names. A mask as `addiu -0x4001` comes from `offFlag`, not from `&= ~FLAG` (this gives `lui; ori`).
- `slti; andi 0xff` before a branch: an inline that takes `const int &` (`isAnim` in `cIDBase.cpp`), its result turned round and handed to `setFlag`.
- `draft.py --unit CustomIDWork` ends with an error: it writes `Del_LightData` of `cWorldLight` with broken arguments; draft single functions with `-f`.
