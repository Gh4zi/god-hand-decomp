# slot_id, slot_reel: the parts that both slot machines share

- `slot_id` (0x1e7118): `SlotId` (numbers, texts, light; file "idslot") and `SlotStick`. `slot_reel` (0x1e7e18): `SlotReel1` of `Slot1`, `SlotReel2` of `Slot2`, both from `SlotReelBase`, the only name of the game.
- `SlotParts` (0x54, set to 0 as a whole) is the start of the stick and of the reels: object, step, timer (`countDown`).
- A reel has 21 pictures; 0x54 on their numbers, 9 = none is asked for. Its angle is `m_Rot.x`; one picture is 360 / 21 degrees.
- Both `Slot1` and `Slot2` make a `SlotId`; `Slot1` starts three `SlotReel1`, `Slot2` moves three `SlotReel2`. `SlotId` ends behind 0x67C (GUESS: 0x680 bytes).
- 180.0f / PI in degrees gives the constant of the game, 57.29578f does not.
- `Slot1` (0x1dfb98): 45 of 47 functions; parked: `moveStart` (98%), `moveRot` (72%). `Slot2` (0x1e4730) is whole.
- `Slot2` draws the picture and the line itself; its `m_Line` counts the middle row first, `Slot1` the upper one. Its texts depend on `m_Language` and on the room (r005, r006).
- The pictures have the names of the test menu of `Slot1` (777, TREASURE_BOX, BAR, BELZE, SHANNON, ELVIS, LITTLE_ZAKO); 6 and 7 start and end the chance.
- A light that blinks: `u16 blink = ~m_X & BLINK_DISP; blink |= BLINK_MOVE; m_X = blink;` (in one expression: another constant).
- `COL` is a union with a `u32` and has no constructor, not even an empty one: otherwise it goes over the stack.
- `SlotReelBase *reel = &m_Reel[1]; if (bitTest(m_Reel[1].m_Flag, ...)) { reel->setStep(...); }`: the address is made in front of the test, the flag is read through `this`.
- A `while` whose test is not doubled in front of the loop and whose addresses are made anew in it: the condition had two parts (`while (!a && !a)`, 0x1dfde0 and 0x1e4970).
- `Slot1::moveStart`: tried again with the present headers, 98.2%: an inline `isPrizePatt` 80%, `0xA0000 << Sys.m_Unknown564` (as `pl00` has it) 96%, the flag in a `? :` 89%, `patts[i]` in a local 93%, the tests in another order 92 to 98%. Not tried: `permute.py`; the constant 8 or
  `g_ps2` taken out in another pass over the loop (`idioms/loops.md`). `moveRot` and the two `move` of `slot_reel` were not touched; the parked texts of `Slot1` need the `#include` lines of `src/Slot1.cpp` (`Sys.h`, `rnd.h`).
- `slot_reel` and `Slot1` were not touched on 31 December 2026 (`SlotReel2::move`: both `isNgPatt` loops and `addNo` still from the first draft); nor were `offSunglass` of `cEm00`, `esp03::setup` and `esp03::Trans`, whose drafts need `cVram.h` and `EspHeap` again.
