# cMessage (0x2ae990 to 0x2b2438)

- Four classes in this order: `cMessage` (list of `MessScript`, up to 0x2af028), `cMessCommon` (static, 0x2af068 to 0x2af380), `cMessDrawFont` (0x2af3f8 to 0x2b1290: one line of text and its ruby), `MessScript` (from 0x2b12a0: drawing by `m_Kind`, then start and end).
- `cMessDrawFont` stands in `cMessage.h` with all members and methods; 27 of its 34 functions are done. Open: `draw`, `drawLetter` (0x2afc48, the long one), `drawMessage`, `drawSelect` (a picture, code 0xA800), `drawNumber`, 0x2b0480 (sets a `MESS_FONT_ENV`),
  0x2b04c0 (a code changes it: 0xB000 size, 0xB200, 0xB300, 0xB600 colour, 0xB700 / 0xB800 bold), 0x2b0610 (width and height of the text), 0x2b0700 (of a line), 0x2b0830. The colours are a table `[kind][5]` 0x30 behind `Message`. `draft.py` compiles and reads well now.
- Loop over the words of a text: `while (1) { if (code) { if (end) break; } else { letter } code += getCodeSize(*code); }`, the letter in the `else`.
- `code >> 15` asks for a code, not `code & 0x8000`. Parked with a reason: `process/parked/cMessage/`.
