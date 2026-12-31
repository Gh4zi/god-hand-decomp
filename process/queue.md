# Queue

Written by the main session. A part is `open`, or `lane N` while an agent works on it. Delete done parts at each checkpoint. Notes of a part: `process/leads/<name>.md`; drafts that nearly match: `process/parked/<unit>/`.
Numbers: open bytes (open functions), 27 December 2026.

## Now in the lanes (31 December 2026, 12:05 UTC)

| lane | part |
| --- | --- |
| 1 | three blocks (`capVu0Atan2`, `MtxInverse`, `setLightMatrix`), r501 19,048 (19), r505, `cModel::makePacketScr`, `selectLight` |
| 2 | `HideModelMgr::move`, `StepDealCard`, `cCockRader`, `cSubScrGodReel`, `cSubScrWaza`, `cCockRoulette`, `cSubScrMenu` |
| 3 | objects: `cOl40`, `KageDraw`, `cOm5a`, `cEm63`, `R0_break` of four (`cScrPiece::move`), `cOm59`, small ones |
| 4 | `pl00`, `cEm00`, `slot_reel`, `Slot1`, `Poker`, `esp03` |
| 5 | `espBase::init`, `espWork`, then part Q: `esp18`, `esp08`, `esp01`, `esp07`, `esp31`, `esp06::blur`, `esp36`, `esp21`, `espSys` |
| 6 | `cGame`, `cEmManage`, `file_2b2438`, `cSceAtManager`, then `cMcSave`, `cMcBoot`, `cMcSys`, `cCoreSave`, `cSaveManager` |
| 7 | constants in and out of loops: `espStrip` 14,304 (3), `Cloth::calcForce`, `PullEmitter` and others |
| 8 | `Quaternion_2` 6,180 (7), the nearly right ones of `Quaternion` and `mesh` |
| 9 | the rest of the sound code, `searchNearPoint`, `cSnd`, `MoveBgmHit` |
| 10 | small system files (`bg_mode` to `dbObj`) |
| 11 | wrong leftovers; `texture`, `main`, `setScrollFlagScrollLayer`, `tim2`, `cCollisionScroll` |
| 12 | the rooms of part M |

## Next

1. **Filters** (`classCFILTER_TAG`, about 15 KB): `drawDepthBlur` 71.7% and `drawDepthBlur2` 68.0% (an always-zero variable of unknown origin is missing: probably an inline function with a parameter that is 0), `drawCrossBlur` (95.6%), `makeClut`, `loadClutAlpha` 99.31%, `clearSmall` 91.38%, with the FAKE in `Fil_clut_set` (`filter.md`).
2. **Shop**: `cSubScrShopMain::moveSkill` 98.53%, `move` 89.1% (only the third loop).
3. **`cIDBase`**: four parked, 0x2acbe8 and 0x2acc50 not begun.
4. What the lanes above give back, always to a fresh `decomp-wall` agent, several functions of different files per agent.

## Reserve

1. In one step, when no lane has open work on it: the names of the motion members of `cObjBase` (list in `Quaternion.md`, 56 users).

## Tools

**T3** (its use is small now, few files are untouched)**:** `process/tools/em_draft.py`, `em_post.py`, `em_batch.py` write drafts of the states of `cEm00` and `pl00` that are nearly the final text (22 to 36 KB per agent). Make the same work for every kind of file (`--class` from the class table and the headers), test on finished functions; put the repairs noted in `enemies.md` in.
**Small:** `draft.py --unit main` fails without `-f`; `rename_func.py --list` drops the ending `__5cEm00`; `card.py --selftest` asks for `cFILTER::ReqBlurEffSpread`, which `image.find()` does not know; `selftest.py` only for the tools that changed; a new name in `config/symbols/` makes all comparisons of its image run again (8 of the 12 s of a check).
**T2:** `sisters.py` compiles a copy inside the file of its pattern, so what only the copy's own headers declare is missing; `sisters.py --write` should bring the `#include`s; `classflow.py` gives wrong class sizes.
**H2e** (low): the contradictions that `check_headers.py` names (`classes.md`). **F4d** (low): names (`names.md`, `process/notes/signatures.csv`). **F9f** (low): the samples of `docs/compiler.md` that match with no form, at most 8 forms each.
**Near-copies by script:** `tools/propagate.py --start` once at each checkpoint, then read its commits (`propagate.md`).
