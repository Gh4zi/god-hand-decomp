# fileLoad (`cDir`, 0x1ff7f8 on)

- All functions match. `getSize` (`return (p->sizeLow + (p->sizeHigh << 16)) * 16;`, matches) stands as `INCLUDE_ASM` only until `.rodata` is complete: 0x40 of 0xB8 bytes.
  Missing are the texts of removed functions from 0x42c6d8 on: "cDir::sceDread End code[%d]\n", "host0:d:/GodHand/data/dll", and those behind them. Write these functions with `/* GUESS */` and the leftovers of the game.
