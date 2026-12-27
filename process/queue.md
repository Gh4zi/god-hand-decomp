# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint. Notes of a part: `process/leads/<name>.md`; drafts that nearly match: `process/parked/<unit>/`.

## First: twelve parts, ready to hand out (one per lane, aim 25 KB each)

| lane | part |
| --- | --- |
| 1 | `cMessage` (63 of 88 open; next the class `cMessDrawFont`; `cMessage.md`), then `cGameObj`, `cModel`, `cSnd_2` (65), `sde_dir`; in passing the drafts: calls through tables of member functions (`draft.md`) |
| 2 | Filters (`filter.md`; the 0xE00 question is solved): 0x29ac10, 0x29e8e0, 0x299de0, 0x29bab8, 0x2a39a8, `roomInit`, `makeClut`, `Fil_clut_set`, names for the seven that have only an address; 0x1ee9a0 |
| 3 | Rooms r601 (7,284), r600 (8,748), r000 (9,760), r022 (7,052), then the parked of r604 and r204 (`rooms.md`) |
| 4 | `setScrollFlagScrollLayer` (18,264; 30 of 74 drafts match untouched, name and land them first), then `main` (14,664), `texture` (19 open), `scroll_set` (6) |
| 5 | `cEm00::setup` (0x2022d0, untouched), `ckDamage` (71%), then the five parked of `clothMove` (0x106bf8 at 96.85% first). Owns `cEm00.h`, `turn.h`, `pl00.h`, `cPlBase.h` |
| 6 | **First and at once: `Poker` begins at 0x1d6db0** (`minigames.md`), then `BlackJack` (no source file yet), `BlackJackId::Trans` with the two `trans` of `DogRace`, then the system files below |
| 7 | `IK` (26), `cSpline` (28), untouched; `Quaternion_2` (15 open), `motion_math` (5), three of `cPlCamera` (`Quaternion.md`; `process/tools/vasm.py` prints vector code readably). At most 4 rounds on one function |
| 8 | `cPadVib`: split it into its files first (`cPadVib.md`; look at 0x2bda20 to 0x2bdf80), then `checkSphereCapsule` and the rest; `PokerId`, `Poker` when lane 6 has landed the border; `cCollisionScroll` (7) |
| 9 | `cEm00`, untouched small ones from 0x256898 on: `createBomb`, `setSuspend`, `setPos` and the others (`enemies.md`); then `tools/permute.py` on the parked 0x252070, 0x253048, 0x268dc8, 0x2557f8; names for 0x22fae0, 0x232500, 0x20da18 |
| 10 | Rooms r021 (10,004), r201 (10,192), r102 (10,536): a second lane for the rooms |
| 11 | Effects (`effects.md`): `esp06`, `esp19`, `esp37`, `esp21`, `esp36`, `esp08`, `esp18`, `esp07` (drafted only); `espBase::init` (96.4%); 11 parked of `espSys` (`addFile`, `removeFile` with early returns); the setters of `espEmitter` |
| 12 | `cOmSetParam`, `cOmItem::R0_wait` (6,736), `cObjBase::KageDraw`, `cOmTrump::Initialize`, `cOmWeapon::R1_boomerang`; then `cOmSub` (10 parked, 14 KB, one form of `addPos` / `addAng` decides them: `cOmSub.md`) |

## Second round (27 December 2026, when the untouched files are out)

| part | files (open bytes) |
| --- | --- |
| V1 | `cModel` 16,616 (19), `cGameObj` 6,252 (14) |
| V2 | `cCollisionScroll` 12,924 (8), `cArea` 5,444 (19), `obb` 3,416 |
| V3 | `espEmitter` 12,412 (7), `espWork` 11,340 (15) |
| V4 | `cOmSub` 14,172 (10; one form of `addPos` / `addAng` decides them), `cOm59` 3,844, `cOl40` 3,500, `cOm60::R0_move` |
| V5 | `cSnd_2` 11,208 (63), `sde_dir` 4,820, `sde_adx` 8,568 |
| V6 | `cSubScrShopMain` 8,460 (4), `cSubScrWaza` 6,144 (2), `cSubScr` 3,272 (6), `cSubScrMenu` 2,996 |
| V7 | `classCFILTER_TAG` 25,240 (14; the row of lane 2 above) |
| V8 | `emCloth` 8,496 (4), `Cloth` 4,476 (9), `cSescr` 4,372 (9), `HideModelMgr::move` 3,784 |
| V9 | `DogRace` 6,820 (5), `Slot1` 5,260, `slot_reel` 3,688, `BlackJack::StepDealCard`, the four pictures `Trans`; `cCockPlBar` 4,228, `cCockMiddleBoss` 4,952, `cCockRader` 3,500, `cCockRoulette` 2,816 |
| V10 | `cGame` 5,316 (10), 0x2b2438 3,208 (10), `cScenario` 2,676, `cSceAtManager` 2,608, `tim2` 3,348, `cCoreSave` 1,740, `cSaveManager` 1,528, `effEvent`, 0x2cd638, `dbClass`, 0x30eee8 |
| V11 | the parked of `cIDBase` (9), `Quaternion` 9,556 (11) |

1. `cEmSetParam` (3), `r103` (2), `r204` (4), `r604` (3), `r505`, `r607`.
2. In one step, when no lane has open work on it: the names of the motion members of `cObjBase` (list in `Quaternion.md`, 56 users).
4. Assembly to be judged by a second agent, small: `sync; ei` (`asm_exit_handler.md`), `bc0f` (`asm_waitdma.md`).
3. Leftovers, by cause: `cEm00` `Move` (99.42%), 0x21fd50 (99.55%), 0x214de0 (99.8%), `ckSeePlayer`, 0x249960, `ckJumpUp`; `DogRace` `moveRace` (99.8%), `checkGoal`, `moveBet`, `init`, `moveDoor`; `cSubScrWaza` `trans` (99.5%), `move` (95.8%); `cSubScrShopMain` (4); `cCockPlBar::move` (99.53%), `cCockMiddleBoss::move`, `removeDead`, `reset`, `moveSelect`, `moveColiseum`;
   `pl00` `moveGodReel` (94.6%), 0x1158e8, `R1_jump`; 11 of `Quaternion`; 7 of `espEmitter`; `cMcSave`, `cMcSys`, `cMcBoot` (6); single functions of finished rooms and objects.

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
