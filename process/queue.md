# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint. Notes of a part: `process/leads/<name>.md`; drafts that nearly match: `process/parked/<unit>/`.

## Running (26 December 2026, 23:00 UTC)

| lane | part |
| --- | --- |
| 1 | Tools: landings, comparisons that depend only on the names they use; then `draft.py` on files with open functions |
| 2 | `ColiseumBattle` (89), 0x125f38 of `pl00`, the wrong leftover behind `__tf4pl00` |
| 3 | Rooms r505, r105, r200, r101, r001, r701, r604 (`rooms.md`) |
| 4 | Empty constructors of `dbObj`; `texture`, `stageData`, `scroll_set`, `PathFinding`, `objCock`, `objScroll`, `main` |
| 5 | `cEm00`, first third: 0x208be0, 0x20a178, 0x21a538, 0x21fd50, 0x2022d0, the destructor (`enemies.md`); then `clothMove`. Owns `cEm00.h`, `turn.h`, `pl00.h`, `cPlBase.h` |
| 6 | `McPort`: `cMcLoad`, `cMcSave`, `cMcBoot` (27 KB), `DispInit`, `GetNewFile` (`McPort.md`) |
| 7 | `obb`, three of `cPlCamera`, `Quaternion`, `Quaternion_2`, `IK`, `cSpline`, `motion_math`; `R0_wait` of `cOl0c`, `cOl1c`, `cOl30`, `cOm57` |
| 8 | `cSubScrShopMain` (15,600), `cSubScrWaza` (12,636) (`cSubScrBase.md`) |
| 9 | `cEm00`, second third: 20 larger states, then the last third from the end downwards |
| 10 | `cEm00`, last third: 0x262000 to 0x271eb0, then to the end |
| 11 | Effects: `espWork`, `espEmitter`, `esp06`, `esp19`, `esp37` and the others (`effects.md`) |
| 12 | `cOl40`, `cOm5a`, `cOmItem`, `cOmThrow`, `cOl21`, `cOmScrfix`, `cObjBase`, `cOl2b`, `cOl1b` (`objects.md`) |

## Reserve, in this order

1. **Rooms without a source** (bytes): r604 5,552; r304 5,628; r404 5,764; r300 6,264; r607 6,432; r204 6,668; r022 7,052; r601 7,284; r600 8,748; r000 9,760; r021 10,004; r201 10,192; r102 10,536; r409 10,640; r700 11,404; r100 11,876; r040 12,292; r020 14,020; r301 17,040; r501 22,068; r103, r003, r500, r508 small.
2. **Minigames**, one lane each: `BlackJackId` with `BlackJack`, `PokerId` with `Poker`, `dogRaceDraw` with `DogRace`.
3. **Large, untouched:** `classCFILTER_TAG` (46,380), `setScrollFlagScrollLayer` (18,264), `cMessage` (14,264), `cPadVib` (12,420), `cMc` (5,660), `sde_dir` (4,820).
4. `cSnd_2` (65 open), `cModel` (19), `cArea` (19), `cGameObj` (14).
5. Leftovers, by cause: cockpit `cCockPlBar::move` (99.53%), `cCockMiddleBoss::move` (49%), `removeDead`, `reset`, `moveSelect`, `moveColiseum`, `cAreaCamManager::search`; `pl00` `moveGodReel` (94.6%), 0x1158e8, `R1_jump` (99%), `ClothReset`; `cEm00` 0x214de0 (99.8%), 0x252070, 0x253048, 0x2557f8, `ckSeePlayer`; `R305Init` (70%); `cOmb3::R0_break` (98.9%).

`SetEffectPos` returns `int` (since 9d7628b): parked functions that call it are worth another try.

## Next, not handed out

**`cCollisionScroll`**: 7 of 44 open (`checkLineFace` first, it is the pattern of `checkSphereFace`), the end of its `.rodata`, `cCollisionSolidBox::update`; `cCollisionSolid` 1 open; `cDamageGive::checkHit` (93.5%).
**System files:** `ColiseumEmSelect` (2 open), `cOtTag` (0x1f6ed8, 3,644), the parked of `cGame`, `cSaveManager` with `cRoomSave::initEm` (sample `process/leads/asm_conv/cRoomSave.cpp`) and `loadWait`, `cSnd` (17 open), `cModel` (19), `cSceAtManager` (6, table 0x3c2650), `cScenario` (6), `cGameObj` (`searchNearPoint` brings `sort()` of the C++ library),
`cEmManage` (5), `cMc` (5,660), `cCoreSave` (5), `cDataManager::load`, `move`, `cMovie::Move`, `cDir::init`, `scroll_set`, `PathFinding`, `cOtManager::getNo`, `texture` (7,320), `cFont`, `dbClass`, `tim2` (4), 0x30e660 of `bg_mode`, `classFADE::move`, `JukeBox` `DispBgm`, 0x193550.
**Rooms** (modules, without `-g`; `rooms.md`, `cEvent.md`): `cEventActor` (10 parked), `cEventMessage::initPlay`, `getInitSeqPtr`, `ClutColorSetWorkInterpolate` (96.5%), `cEventEnv::calcObjSync` (52%); whole rooms by size, r206, r305, r105, r505 first; the two parked of r500. In r505 or r501 the open question of `fpuFraction` (`asm_conv_review.md`): one full match there decides it, then `RoundFloat`.
**Objects** (`objects.md`, `cOmWeapon.md`): `cOmItem` (26), `cOmThrow` (15), `cOl21` (12), `cOmScrfix` (15), `cObjBase` (13), `cOmWeapon::R1_boomerang`, `cOmTrump::Initialize`, `cOmSetParam`, b5, 1f, 0e where open; `cOmBase::checkDamage` is parked. `R0_wait` of `cOl0c`, 1c, 30, `cOm57` waits for `Quaternion`; 0x133bc8 for the inline product of two matrices.
**Large:** `setScrollFlagScrollLayer` (18,264), `objScroll` (6,032), `cPadVib` (12,420), `cMessage` (14,264), `main` (0x30ac40, 14,664), 0x30fe68 (10,400, one `switch` that makes objects), `clothMove` (17,712), `classCFILTER_TAG` (46,380).
**Mathematics:** `cArea` (19 open, the scaled `hitCheckQuad` 93%), `Quaternion` (11,788), `Quaternion_2` (17,964), `cSpline` (7,600), `IK` (15,916), `mesh` (3), `MtxInterpolate`, 10 parked of `messScript`.
**Player:** `pl01`, `pl03`. **Minigames, one lane each:** `BlackJackId`, `BlackJack`; `PokerId`, `Poker`; `dogRaceDraw`, `DogRace`. **Other:** `ColiseumBattle` (89), `CustomIDWork`, `cIDBase`, `cSeData`, `cSescr`, `emCloth`, `HideModelMgr`, `dbObj`, `McPort`, `cEmdManager`, `cEmSetParam`.
**Groups without a finished member:** 0x3139e0 (56 functions of 112 bytes), 0x1a8b38 (4). **Sound** (low; three agents were at it): 17 of `sde_ssq`, 6 of `sde_testmenu`, 4 of `sde_system`, compiled with `-g0 -fstatic-dtors`.

## Tools

**T3 (lane 1):** `process/tools/em_draft.py`, `em_post.py`, `em_batch.py` write drafts of the states of `cEm00` and `pl00` that are nearly the final text (22 to 36 KB per agent). Make the same work for every kind of file (`--class` from the class table and the headers), test on finished functions; put the repairs noted in `enemies.md` in. This is the largest gain that is left.
**Small:** `rename_func.py --list` drops the ending `__5cEm00`; `card.py --selftest` asks for `cFILTER::ReqBlurEffSpread`, which `image.find()` does not know; `selftest.py` only for the tools that changed; a new name in `config/symbols/` makes all comparisons of its image run again (8 of the 12 s of a check).
**T2:** `sisters.py` compiles a copy inside the file of its pattern, so what only the copy's own headers declare is missing; `sisters.py --write` should bring the `#include`s; `classflow.py` gives wrong class sizes.
**H2e** (low): the contradictions that `check_headers.py` names (`classes.md`). **F4d** (low): names (`names.md`, `process/notes/signatures.csv`). **F9f** (low): the samples of `docs/compiler.md` that match with no form, at most 8 forms each.
**Near-copies by script:** `tools/propagate.py --start` once at each checkpoint, then read its commits (`propagate.md`).
