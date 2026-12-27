# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint. Notes of a part: `process/leads/<name>.md`; drafts that nearly match: `process/parked/<unit>/`.
Numbers: open bytes (open functions), 27 December 2026.

## First: A, a study by `decomp-wall`, then a second, fresh agent that tries to refute it

Five kinds of instructions that C++ may not give; the four conditions of `CLAUDE.md` §4 for each, one by one; no helper lands before the main session has decided.

| what | where | waits for it |
| --- | --- | --- |
| product of two matrices, inline | `asm_vec.md`, `cGameObj.md` | `cModel::makeTag`, 0x14c7e8 (3,856), `cCollisionSolidBox::update`, 0x133bc8 and others: 9 places |
| the fraction, `fpuFraction` | `asm_conv_review.md`: needs one full match; nearest `MoveScroll` of r501, 95.5% | five functions of r501, r505 `ElectricTask`, `RoundFloat` |
| `sync; ei` at the end of an interrupt handler | `asm_exit_handler.md`: the modules are not searched yet | two of `main` (436) |
| `bc0f`, the wait for the DMA | `asm_waitdma.md`: no second place searched for | `cMoviePlayer::WaitDma` (40) |
| functions that are as a whole assembly | `mtx.md`, `cArea` (12: `capVu0...`, `Adjust_theta`), `unpackF16`, `unpackF16x4` | to be reported apart (`config/vector_functions.csv`), if it holds |

## The parts (one per lane; `decomp-wall` where a W stands)

| part | files |
| --- | --- |
| B, W | Nearly right and large: `cSubScrWaza::move` 5,348 (95.8%), r020 `titleGameSel` (99.87%) and `titleLevelSel` (94%), `cCockRader::move` (90.3%), `HideModelMgr::move` 3,784 (93.2%), `DogRace::moveRace` (99.8%), `BlackJack::StepDealCard` 2,392 (90.3%) |
| C, W | Filters: `classCFILTER_TAG` 16,644 (11); one palette loop decides `drawDepthBlur`, `drawDepthBlur2`, `Fil_clut_set`; then `drawCrossBlur` (95.6%), `makeClut`; the small ones nobody has begun (`filter.md`) |
| D, W | Effects with packets: `esp03::setup` (99.02%), `esp37::Trans` (97.25%, cause known) with `esp03::Trans`, `espStrip` 14,304 (3) (`effects.md`) |
| E | `espEmitter` 12,412 (7), `espWork` 11,340 (15), with their three wrong leftovers |
| F | `cModel` 10,076 (7; begin with `Tag_set_rate`), `cGameObj` 6,252 (14), `cGameObj.md` |
| G | `cSnd_2` 8,216 (28; the two large ones 0x2d0ea0, 0x2d22f0), `cSnd` 2,364 (10), `sde_dir` 4,820 (7), `sde_adx` 8,568 (10) |
| H | `Cloth` 4,476 (9), `cSescr` 4,372 (9), `effEvent` 1,348 (10), 0x2cd638, 0x30eee8, `dbClass`: untouched; then `emCloth` 8,256 (2) |
| I, W | `cCollisionScroll` 7,860 (5): `ChkLine`, `checkSphere` and `checkSphereSolid` (both 97.1%), `checkLineSolid`; `ObbCheckObb` 3,044 (99.61%, the order of two constants) |
| J | `Quaternion` 9,556 (11), `Quaternion_2` 6,180 (7; the four `Gp_draw_..` are one picture, 90 to 98%), `IK` 7,360 (4), `mesh` 1,888 |
| K | `setScrollFlagScrollLayer` 7,868 (9; `hitCkBox`, `SetActionCatch` not begun), `scroll_set` 1,420 (5), `main` 7,236 (10; `systemInit` 97.9%, `checkSoftReset` 95.7%, `drawScaledPicture` 99.25%), `texture` 2,624 (5), `tim2` 3,348 (4) |
| L | `cSubScrShopMain` 8,460 (4), `CustomIDWork` 7,144 (11; one cause for four, `Light_curent_set2` first), `cIDBase` 4,272 (10) |
| M | Rooms: r103 3,404, r204 3,712, r601 `taskBattle` (96.6%), r700 `taskLight` (98.4%), r304 `taskDoors` (99.2%), r607, r500, r105, r305, r003, r000 0x2358 , r301 (`R301Init`, the cannon game) (`rooms.md`) |

## Reserve

1. **System files**: `cGame` 5,316 (10), 0x2b2438 3,208 (10), `cScenario` 2,676, `cSceAtManager` 2,608, `cEmManage` 2,020, `cMcSave`, `cMcBoot`, `cMcSys`, `cCoreSave`, `cSaveManager`, `cEmSetParam`, `bg_mode`, `classFADE`, `PathFinding`, `JukeBox`, `cOtTag`, `iopload`.
2. **Objects**: `cObjBase::KageDraw`, `cOl40` 2,992 (2), `cOmWeapon` 2,660, `cOm57`, `cOm59`, `cOm5a`, `cOl1c`, `cOl30`, `cOl0c`, `cEm63`, `cOmDoor`, one function each in about ten more.
3. **Effects, one large function each**: `esp18` 3,764, `esp08` 3,168, `esp01` 2,892, `esp07` 2,636, `esp31` 2,540, `esp06::blur`, `esp36`, `esp21`; `espSys` (8).
4. **Player and enemies**: `pl00` 6,188 (6; `moveGodReel`), `cEm00` 3,892 (0x268dc8, 0x249960, 0x26e7a0), `slot_reel` 3,688, `Slot1` 5,260, `Poker` (3 small).
5. **r501** 19,048 (19): only after part A has decided the fraction. The room stands as a draft in `process/parked/r501/r501.cpp`; `StateNeutral` and `result` are not written.
6. **Sound** (low; three agents were at it): 17 of `sde_ssq`, 6 of `sde_testmenu`, `sde_aix`, `sde_adxt`, `sde_acx`, 4 of `sde_system`, compiled with `-g0 -fstatic-dtors`.
7. In one step, when no lane has open work on it: the names of the motion members of `cObjBase` (list in `Quaternion.md`, 56 users).
8. `searchNearPoint` of `cGameObj` needs `sort()` of the C++ library (`STATE.md`).

## Tools

**T3** (its use is small now, few files are untouched)**:** `process/tools/em_draft.py`, `em_post.py`, `em_batch.py` write drafts of the states of `cEm00` and `pl00` that are nearly the final text (22 to 36 KB per agent). Make the same work for every kind of file (`--class` from the class table and the headers), test on finished functions; put the repairs noted in `enemies.md` in.
**Small:** `draft.py --unit main` fails without `-f`; `rename_func.py --list` drops the ending `__5cEm00`; `card.py --selftest` asks for `cFILTER::ReqBlurEffSpread`, which `image.find()` does not know; `selftest.py` only for the tools that changed; a new name in `config/symbols/` makes all comparisons of its image run again (8 of the 12 s of a check).
**T2:** `sisters.py` compiles a copy inside the file of its pattern, so what only the copy's own headers declare is missing; `sisters.py --write` should bring the `#include`s; `classflow.py` gives wrong class sizes.
**H2e** (low): the contradictions that `check_headers.py` names (`classes.md`). **F4d** (low): names (`names.md`, `process/notes/signatures.csv`). **F9f** (low): the samples of `docs/compiler.md` that match with no form, at most 8 forms each.
**Near-copies by script:** `tools/propagate.py --start` once at each checkpoint, then read its commits (`propagate.md`).
