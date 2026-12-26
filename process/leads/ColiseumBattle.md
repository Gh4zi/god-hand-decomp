# ColiseumBattle (0x1ee9c8 to 0x1f357c): the battles of the arena

- Written as a whole with its data: `ColiseumBattle` (the states, the 51 battles by the tables `InitTbl` and `MoveTbl`) and `ColiseumBattleId` (the picture).
- Only 0x1ee9a0 at its beginning is open: 36 bytes, called by `DogRace` (0x1e9e40), a method of another class (a pointer at 0x0 whose byte 0x2F4 gets 2; 0x4, 0x2C, 0x30 cleared). It belongs to the file before.
