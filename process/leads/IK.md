# IK (0x152448 to 0x1563f0)

- Not begun by hand: `process/tools/draft.py --unit IK` gives readable drafts of `setMotion` and `InverseKinematics` (9 s). The file is surely several: IK (0x152448 to 0x153b00), then texture and
  model settings (`Trans_Clipmatrix_set`, 0x153b00 on, `setModelRefTag`, `setMeshTestReg`, `setMeshAlphaReg`), which are no methods.
- `placeHand` (0x153808: obj, parts, pos) and `bendTwoParts` (0x153158: parts, parts, parts), names of ours, take no `this` of IK: the first places the hand with its own turn, the second bends the two parts.
- Members of `cParts` that `setMotion` explains: 0x158 length to the next part (f32), 0x160 to 0x16C a Quaternion (the turn to the straight bone, inverted), 0x1A0 the axis of the joint, 0x1B0 how far the ground lifts the foot (f32);
  flags 0x2000 first part of a chain, 0x4000 a chain that is steered, 0x8000 its end, 0x10000 / 0x20000 / 0x40000 / 0x80000 the axis the bone lies on. `IK::field_0x00` is an f32 (1.0f).
- `setMotion` reads the chains from the first tracks of the motion: byte 0 part (0x7F ends), byte 4 the axis 1 to 6 (+z -z -x +x +y -y).
- Done: everything from `makeMeshPacketSkin` (0x154a90) to `setMeshAlphaReg`, the packets of the meshes. `placeHand` and `Trans_Clipmatrix_set` too. Open: the five others in front of it (none tried by hand; `draft.py --unit IK` gives them) and the
  constructors of the table `VuPrgTbl` (0x155dc8, 0x1563d0: `process/parked/IK/VuPrgTbl.cpp`).
- 0x153b00 and 0x154240 (cModel, MESH) fill `MESH::VU_PACKET` for each frame, without and with weights: `mtx`, `texMtx`, `clipMtx` (= `ScreenMtx`), colour, fog.
- Packets in a loop: many constants are taken out of it. One that must be loaded in the loop all the same was taken out too and got no register; whether it moves, and when, depends on how long it lives:
  `p->set(tag, vif0, vif1)` (an inline function, lives longer) against three assignments. `int max = 38;` inside the loop in place of the bare number brought the last one.
- A comparison whose result nobody uses, and a value worked out twice around it: an `if` stood there whose two ways gave the same code.
