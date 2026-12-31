# DogRace, DogRaceId, DogRaceDog (0x1e90f8 to 0x1ee9c8): the dog race of the casino

- `DogRace` ends at 0x2A10; the 0x6280 bytes of `operator new` in `R000Init` belong to an object of r000 that holds it, `ColiseumEmSelect` (0x2A10) and `JukeBox` (0x61F0). The base `SlotParts` (step, timer) is that of the slot machines.
- `DogRaceId`: three pictures from "iddograce" (`ID_DATA_DOG_RACE` 20): bet (45 works), start and mark (6), result (29). `DogRaceDog`: a dog, its object is `cOm71`.
- Forms that matched: the parameters of a dog are copied into a local (`getParam(param)`), loops over the dogs with `pDog++` next to `i`, `getPos(pos)` with a reference, `setPos(cVec)` by value; a flag by its number with a test (`setFlag`, `ckFlag`).
- All is done. In `moveRace` a dog is shown by a function of its own (`show`), in `moveBet` and `moveResult` by `setDisp(true)`: the mask lives longer in the first. `DogRaceResultId` is a file of its own (its literals begin on a new 16 bytes).
- `cPadVib` was not begun. Its unit (0x2bb040) holds `cCollisionShape` (0x2bb040 to 0x2bd9ff), `cCollisionUtils` (0x2bda20 to about 0x2bdf7f) and `cPadVib` (0x2bdf80 to 0x2be550): borders to be set in `config/units.csv` first.
