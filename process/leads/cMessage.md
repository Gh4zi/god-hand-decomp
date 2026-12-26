# cMessage (0x2ae990 to 0x2b2438)

- Four classes in this order: `cMessage` (list of `MessScript`, up to 0x2af028), `cMessCommon` (static, 0x2af068 to 0x2af380), `cMessDrawFont` (0x2af3f8 to 0x2b1290: one line of text and its ruby), `MessScript` (from 0x2b12a0: drawing by `m_Kind`, then start and end).
- `cMessDrawFont` has no header yet: `setEnvInit`, `setBodyData`, `setRubyData`, `setDrawCounter`, `setDrawPos(f32, f32, eMessDrawFontPosAtt)`, `draw(f32 *, f32 *)` have their names. Write the class first, then `draft.py`: 11 of its functions matched without it.
- `code >> 15` asks for a code, not `code & 0x8000`. Parked with a reason: `process/parked/cMessage/`.
