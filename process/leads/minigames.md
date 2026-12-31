# The card games of the casino (r007): BlackJack, Poker
- `BlackJackId` (0x1d4d80) is the pattern for `PokerId`: buttons with `u8` states (LIGHT, ON, OFF), `Set..Blink(bool)`, `Set..Move(u16)`. In all `Move` functions `default:` stands beside `case MOVE_OUT:` (8 misses at once without it).
  Colours: `from.r = 0x60;` one by one in `SetColorAnimSin`, `from.r = from.g = from.b = 0x80;` in `SetColorAnimNormal`.
- `BlackJack` is complete. It is the pattern for `Poker`: `m_Step` with a table of member functions, `u32 m_SubStep` (as `int` every small `switch` has another tree), `if (m_Timer == 0) { .. } else { m_Timer--; }` and no helper for it,
  `SetStep()` writes `m_SubStep` first, `BlackJackCard` (`Open`, `Close`, `OpenMove`, `CloseMove`; the card of `Poker` has bits 3 and 4 and another speed), `IsBust(..) ? HAND_BUST : HAND_POINT`, `flagTest` in the loop of `DrawCard` (`bitTest` lets it count down).
  `cVec from(..)` that nothing reads stands in front of `rate` where a card slides.
- `BlackJackId` ends at 0x1d6da8, `Poker` begins at 0x1d6db0: with the constructor of a card, like `BlackJack` at 0x1d0c78. The end of `BlackJackId` (0x1d69a0 to 0x1d6dac: point displays, `SetFilter`, `SetBetFront`) is the pattern for the end of `PokerId`.
- `BlackJackId`, `PokerId`, `DogRaceId` and `DogRaceResultId` are complete (the picture behind the numbers: `getStencilCockpitAddr()`). `Poker` is complete.
  What matched there: `IsWaitEnd()` as an inline `bool` with two `return`s; a card that flies: `f32 x = ..; f32 y = ..;` first, then both stores (try it for `BlackJack::StepDealCard`); `SetPrizeTable()` inline; `GetNumber()` of the card returns `int`.
- `BlackJack::StepDealCard` was not touched in the last session: its headers are unchanged, 90.3% stands. Next: `u32 mask`-like longer lives and the two loop passes (`idioms/loops.md`), a getter for the card (`getCard(i)`), as `DogRaceDog::getName()` solved `DogRace::init`.
- `BlackJackId`, `PokerId`, `DogRaceId` and `DogRaceResultId` are complete (the picture behind the numbers: `getStencilCockpitAddr()`). `Poker` is written but for `IsTwoPair`, `IsOnePair`, `GetRandom` (`process/parked/Poker/`).
  What matched there: `IsWaitEnd()` as an inline `bool` with two `return`s; a card that flies: `f32 x = ..; f32 y = ..;` first, then both stores; `SetPrizeTable()` inline; `GetNumber()` of the card returns `int`.
