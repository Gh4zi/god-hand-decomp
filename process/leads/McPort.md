# The module McPort (the memory card)
- Files: `cMcPort` (commands of the library), `cMcSys` (what the screens share), `cMcBoot`, `cMcLoad`, `cMcSave` (derived from `cMcSys`, virtual destructor without a body, one global object each). Layout of `cMcSys`, `GH_SAVE_WORK` and all marks: `cMcSys.h`. All functions carry their names.
- Open: `fileLoad` of `cMcBoot` and `cMcSave`, `makeSaveData`, `cMcSys::setProgressCheck` and `GetNewFile` (`process/parked/`); all else is done, with data.
- What decided the matches: `setStep` stores `m_Step`, `m_SubStep`, `m_Count` in this order; `no % 32` in the shift of `isFile()`; results of the library that all give the same error still have a `case` with a body of its own each;
  `m_Error = ...` falls through into `default: setStep(STEP_ERROR)`; end of a loop as `for (;;)` with the exit first and `return`s.
- The texts of the windows are not read: the names of `m_Mess` and `m_Error` are GUESS.
