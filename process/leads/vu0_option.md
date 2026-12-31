# The option `-mvu0-use-vf0-vf15`: probably set for the whole game (31 December 2026)

An option of build 1.36 itself ("Specify the range of vu0 registers to use"), no changed compiler. It gives the compiler 15 registers more. The loop pass counts them: T in the rule of
`tools/loops.py` starts at **79 in place of 64** (without a call 158). Nothing else was seen to change.

**For it**
- Plain source of `clearSmall` and `drawCrossBlur` matches, and five loops of three functions of `classCFILTER_TAG` ask for exactly 79. `vf0-vf31` (95) is refuted: 9 of the 35 functions of that file are lost.
- Of 377 C++ files of the main program 368 are the same with it, of 109 of the modules 107.
- Parked drafts, compiled again without a change of their text (26 better, four of them of `classCFILTER_TAG`; 6 worse; the worse ones were fitted to 64):
- `src/Cloth.cpp` `calcForce__5Cloth` 93.33% -> MATCH
- `src/Quaternion_2.cpp` `Gp_draw_fan__FPA3_CfPCfT1UiUiiPUiUiUiPC7GP_INFO7eOtTypeUi` 90.68% -> 95.96%
- `src/Slot1.cpp` `moveStart__5Slot1` 98.23% -> MATCH
- `src/cCoreSave.cpp` `translateSaveItem__9cCoreSaveUsUsRC7cMatrix` 58.54% -> 60.98%
- `src/cDataManager.cpp` `move__12cDataManager` 89.41% -> MATCH
- `src/cIDBase.cpp` `restartWorkAnim__7cIDBaseP7cIDWorkUs` 79.14% -> 99.28%
- `src/modules/cMcSave.cpp` `fileLoad__7cMcSave` 84.30% -> 98.35%
- `src/cOmDoor.cpp` `R0_break__7cOmDoor` 97.12% -> MATCH
- `src/cOmScrfix.cpp` `R0_break__9cOmScrfix` 96.11% -> MATCH
- `src/cOmb3.cpp` `R0_break__5cOmb3` 98.94% -> MATCH
- `src/cOme9.cpp` `R0_break__5cOme9` 98.91% -> MATCH
- `src/cSceAtManager.cpp` `getJumpUpPoint__13cSceAtManagerRC4cVecP4cVecPf` 49.12% -> 77.19%
- `src/cSubScr.cpp` `Draw_Line_sc__FPA3_fUiUib` 99.16% -> MATCH
- `src/cSubScrShopMain.cpp` `move__15cSubScrShopMain` 89.12% -> 99.18%
- `src/classCFILTER_TAG.cpp` `clearSmall__16classCFILTER_TAGi` 91.38% -> 99.14%
- `src/classCFILTER_TAG.cpp` `drawCrossBlur__16classCFILTER_TAG` 95.64% -> MATCH
- `src/classCFILTER_TAG.cpp` `drawDepthBlur2__16classCFILTER_TAG` 67.99% -> 94.16%
- `src/classCFILTER_TAG.cpp` `drawDepthBlur__16classCFILTER_TAG` 71.73% -> 95.71%
- `src/espSys.cpp` `createEmitters__FUiP8EST_DATAP4cObjT2P12tagEFF_PARAMiiUs` 68.89% -> 86.67%
- `src/espWork.cpp` `TransEsp__Fv` 59.26% -> 84.26%
- `src/espWork.cpp` `calcCorner__7espBasePA3_i` 92.57% -> 93.17%
- `src/pl00.cpp` `checkClearFire__4pl00` 77.97% -> MATCH
- `src/modules/r301CannonGame.cpp` `ChkMastCannonBallHit__15cR301CannonGame` 67.57% -> MATCH
- `src/modules/r301CannonGame.cpp` `ChkPlCannonBallHit__15cR301CannonGame` 90.20% -> MATCH
- `src/modules/r305.cpp` `R305Init__Fv` 70.20% -> MATCH
- `src/tim2.cpp` `Tim2Load__FUcP15TIM2_FILEHEADERUiUi` 78.15% -> MATCH

**Against it, to be solved first:** functions in `src/` that match now and are lost with it. Several have a FAKE or an odd form, so they may have been fitted to 64 (as `Fil_clut_set` was: its FAKE is another one now).
- `src/cCockRader.cpp` `move__10cCockRader` 89.58%
- `src/cCollisionScroll.cpp` `checkSphereSolid__16cCollisionScrollP4cObj` 98.74%
- `src/cDvd.cpp` `Start__4cDvd` 93.10%
- `src/cOl40.cpp` `checkPartDamage__5cOl40` 89.05%
- `src/cSnd_2.cpp` `MoveRoomBgm__4cSnd` 88.34%
- `src/classCFILTER_TAG.cpp` `Fil_clut_set__FUi` 62.37%
- `src/clothMove.cpp` `ClothHitLink__FP4cVecT0P14CLOTH_HIT_LIST` 99.14%
- `src/texture.cpp` `loadTim2__5cVramP15TIM2_FILEHEADERPiT2i` 53.69%
- `src/tim2.cpp` `Tim2LoadTexture__FiUiiiiPv` 75.84%
- `src/modules/r020.cpp` `titleLevelSel__5cR020` 96.54%
- `src/modules/r301CannonGame.cpp` `ChkCannonBallReflect__15cR301CannonGame` 91.71%

**To do (main session):** decide whether it goes into `config/compiler.json` for all C++ files or, until the functions above are done, for single files through `units` (`"src/classCFILTER_TAG.cpp": {"add": "-mvu0-use-vf0-vf15"}`
was tried: 37 of 37 match). The file is protected. The files with an option of their own (`sde_*`) were not looked at in the first list. Then: `retry_parked.py` over everything, `T starts at 64` in `tools/loops.py` and
`process/idioms/loops.md`, `--flags "-O2"` as the default of `loops.py`, `gcse.py`, `lreg.py`, and `docs/compiler.md`. Ready forms for `classCFILTER_TAG`: `process/parked/classCFILTER_TAG/`.
To try it now: `try.py ... --add " -mvu0-use-vf0-vf15"` (with the space in front).
