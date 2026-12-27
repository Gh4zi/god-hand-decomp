# IK (0x152448 to 0x1563f0)

- `setMotion`, `bendTwoParts` match, `InverseKinematics` is parked at 92.2% with all its operations (`process/parked/IK/`). Not begun: 0x153b00 `updateMeshPacket` (1,856), 0x154240 `updateMeshPacketSkin` (2,124).
  The file is surely several: IK (0x152448 to 0x153b00), then texture and model settings (`Trans_Clipmatrix_set`, 0x153b00 on, `setModelRefTag`, `setMeshTestReg`, `setMeshAlphaReg`), which are no methods.
- `placeHand` (0x153808: obj, parts, pos) and `bendTwoParts` (0x153158: parts, parts, parts), names of ours, take no `this` of IK: the first places the hand with its own turn, the second bends the two parts.
- The members of `cParts` for IK and its flags (12 to 22) have names in `cParts.h`.
- `setMotion` reads the chains from the first tracks of the motion: byte 0 part (0x7F ends), byte 4 the axis 1 to 6 (+z -z -x +x +y -y).
- Done: everything from `makeMeshPacketSkin` (0x154a90) to `setMeshAlphaReg`, the packets of the meshes. `placeHand` and `Trans_Clipmatrix_set` too. Open: the five others in front of it (none tried by hand; `draft.py --unit IK` gives them) and the
  constructors of the table `VuPrgTbl` (0x155dc8, 0x1563d0: `process/parked/IK/VuPrgTbl.cpp`).
- 0x153b00 and 0x154240 (cModel, MESH) fill `MESH::VU_PACKET` for each frame, without and with weights: `mtx`, `texMtx`, `clipMtx` (= `ScreenMtx`), colour, fog.
- Packets in a loop: many constants are taken out of it. One that must be loaded in the loop all the same was taken out too and got no register; whether it moves, and when, depends on how long it lives:
  `p->set(tag, vif0, vif1)` (an inline function, lives longer) against three assignments. `int max = 38;` inside the loop in place of the bare number brought the last one.
- A comparison whose result nobody uses, and a value worked out twice around it: an `if` stood there whose two ways gave the same code.
