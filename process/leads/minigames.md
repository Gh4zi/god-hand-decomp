# The card games of the casino (r007): BlackJack, Poker
- `BlackJackId` (0x1d4d80) is the pattern for `PokerId`: buttons with `u8` states (LIGHT, ON, OFF), `Set..Blink(bool)`, `Set..Move(u16)`. In all `Move` functions `default:` stands beside `case MOVE_OUT:` (8 misses at once without it).
  Colours: `from.r = 0x60;` one by one in `SetColorAnimSin`, `from.r = from.g = from.b = 0x80;` in `SetColorAnimNormal`.
- The functions 0x1d69a0 to 0x1d6dac still stand in the file `Poker`, but belong to `BlackJackId` (dealer's and player's points, results, the dark filter 0x1E).
- `BlackJack` (0x1d0c78) is read, not written. `m_Card[52]` 0x1634 (`cOmTrump *`, `u32` flags: bit 0 in the pack, 1 face up, 2 turning), pointers to the player's five 0x17D4, the dealer's five 0x17E8, `u16` numbers of them 0x17FC, 0x17FE,
  `m_Flag` 0x1800 (0 end, 1 test menu, 2 can double, 3 keeps the bet), `m_Step` 0x1804, `m_SubStep` 0x1808, `m_Timer` 0x180C, largest bet 0x1810, bet 0x1814, prize 0x1818, camera 0x181C, `s16` fixed cards for the test 0x1822, 0x182C (0x34 = none).
  `Main` calls through the table of member functions D_003BDF58. Steps: 1 bet, 2 most, 3 deal, 4 leave, 5 cards are dealt, 6 hit, 7 stand, 8 double, 9 and 11 one more card, 10 the dealer, 14 to 18 results, 19 cards away.
  Card value: `cOmTrump` + 0x604, 0 = ace (1 or 11). The cards slide: 20 frames, x from place + 1 to place (D_005680F0, D_00568080). `Poker` has the same card functions (0x1d6db0 to 0x1d6fcc) with bits 3 and 4 and another speed.
- Border of `Poker`, read but not yet changed in `config/units.csv`: it should begin at 0x1d6db0, not 0x1d69a0. 0x1d69a0 calls `BlackJackId::SetDisp` twice (works 0x1C and 0x1D) and is called by `BlackJack` (0x1d49e0);
  0x1d6db0 is a small constructor (0 at 0x0, 8 at 0x4) that `Poker::Poker` calls twice, and 0x1d0c78, the first function of `BlackJack`, has the same instructions: both files begin with it.
  To do: that start in `config/units.csv`, `SetDealerPoint` and `SetPlayerPoint` from `config/symbols/Poker.csv` to `BlackJackId.csv`, `configure.py` and `ninja`, then the functions 0x1d69a0 to 0x1d6dac in `src/BlackJackId.cpp`.
- `src/BlackJack.cpp` does not exist: `tools/newunit.py BlackJack` comes before `process/tools/draft.py --unit BlackJack`.
