# cMessage (0x2ae990 to 0x2b2438)

- Four classes in this order: `cMessage` (list of `MessScript`, up to 0x2af028), `cMessCommon` (static, 0x2af068 to 0x2af380), `cMessDrawFont` (0x2af3f8 to 0x2b1290: one line of text and its ruby), `MessScript` (from 0x2b12a0: drawing by `m_Kind`, then start and end).
- All functions match. `clearField0xbf0` (`{ field_0xbf0 = 0; }`, matches) stands as `INCLUDE_ASM` only until the data of the file are written: a complete file must also have its `.data`
  (0x1AC bytes from `Message` 0x3c23a4 on, now only `extern`) and `.bss`.
- The data of the file is only declared: `MessWaitTime` 0x3c23a8 (90), `MessFontColor` 0x3c23b0, `MessWindowPart` 0x3c2478, three colours nobody reads at 0x3c2540, `MessWindowColor` 0x3c254c; `.bss`: `MessWindow`, `MessScriptEmpty`.
- `getFont()->` where a member of the font is stored and the font is used again.
- Loop over the words of a text: `while (1) { if (code) { if (end) break; } else { letter } code += getCodeSize(*code); }`, the letter in the `else`.
- `code >> 15` asks for a code, not `code & 0x8000`.
