# IK (0x152448 to 0x1563f0)

- Not begun by hand: `process/tools/draft.py --unit IK` gives readable drafts of `setMotion` and `InverseKinematics` (9 s). The file is surely several: IK (0x152448 to 0x153b00), then texture and
  model settings (`Trans_Clipmatrix_set`, 0x153b00 on, `setModelRefTag`, `setMeshTestReg`, `setMeshAlphaReg`), which are no methods.
- 0x153808 (obj, parts, pos) and 0x153158 (parts, parts, parts) take no `this` of IK: the first places the hand with its own turn, the second bends the two parts.
- Members of `cParts` that `setMotion` explains: 0x158 length to the next part (f32), 0x160 to 0x16C a Quaternion (the turn to the straight bone, inverted), 0x1A0 the axis of the joint, 0x1B0 how far the ground lifts the foot (f32);
  flags 0x2000 first part of a chain, 0x4000 a chain that is steered, 0x8000 its end, 0x10000 / 0x20000 / 0x40000 / 0x80000 the axis the bone lies on. `IK::field_0x00` is an f32 (1.0f).
- `setMotion` reads the chains from the first tracks of the motion: byte 0 part (0x7F ends), byte 4 the axis 1 to 6 (+z -z -x +x +y -y).
- Four functions match as drafted: 0x1551c0, 0x1552d0, `setMeshAlphaReg`, 0x1563d0.
