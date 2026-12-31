# IK (0x152448 to 0x1563f0)

  The file is surely several: IK (0x152448 to 0x153b00), then texture and model settings (`Trans_Clipmatrix_set`, 0x153b00 on, `setModelRefTag`, `setMeshTestReg`, `setMeshAlphaReg`), which are no methods.
- `placeHand` (0x153808: obj, parts, pos) and `bendTwoParts` (0x153158: parts, parts, parts), names of ours, take no `this` of IK: the first places the hand with its own turn, the second bends the two parts.
- The members of `cParts` for IK and its flags (12 to 22) have names in `cParts.h`.
- `setMotion` reads the chains from the first tracks of the motion: byte 0 part (0x7F ends), byte 4 the axis 1 to 6 (+z -z -x +x +y -y).
- Packets in a loop: many constants are taken out of it. One that must be loaded in the loop all the same was taken out too and got no register; whether it moves, and when, depends on how long it lives:
  `p->set(tag, vif0, vif1)` (an inline function, lives longer) against three assignments. `int max = 38;` inside the loop in place of the bare number brought the last one.
- A comparison whose result nobody uses, and a value worked out twice around it: an `if` stood there whose two ways gave the same code.
- All functions are done but for the two constructors of the table `VuPrgTbl` (0x155dc8, 0x1563d0). They match too (383 of 383, whole build and the selftest passed on 31 December): `git apply process/parked/IK/VuPrgTbl.patch`.
  It is not in main because it needs a second name for one address (`second` in `config/symbols/`, `tools/given.py`, `configure.py`) and the protected `tools/objcmp.py`, `tools/selftest.py`: the main session decides and lands it (`ALLOW_PROTECTED=1`).
  The table is a plain struct, the compiler clears each element with `memset` itself; the end of one piece and the start of the next are two names in the source, for the game makes the address twice.
- `InverseKinematics`: `bitOff(pEnd->m_PartsFlag, ..)` stands in both arms of the last `if`. Two uses with a life of 2 each are enough for the constant to leave the loop; the plain `&= ~0x200000` has a life of 1 and stays. The other differences followed from it.
- `updateMeshPacket`: rows of four numbers are array assignments (`pVu->texMtx[3] = color;`); the fog constants of FOG_OFF are the same formula with 3000000 and 4000000.
