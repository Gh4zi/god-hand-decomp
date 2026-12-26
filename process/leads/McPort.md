# The module McPort (the memory card)
- Files: `cMcPort` (commands of the library), `cMcSys` (what the screens share), `cMcBoot`, `cMcLoad`, `cMcSave` (derived from `cMcSys`, virtual destructor without a body, one global object each). `cMcSave.h` holds only `Main` of the three:
  move each class into a header of its own when it is written. Layout of `cMcSys`, `GH_SAVE_WORK` and all marks: `cMcSys.h`. All functions carry their names. `cMcBoot`, `cMcLoad`, `cMcSave` are untouched, but read completely; the following is from the code.
- `cMcLoad` is done (all functions and data), `cMcSave` 45 of 49 (`process/parked/cMcSave/`). Open: `cMcBoot`, whole file; take over from `cMcLoad.cpp`: `workInit`, `slotCheck`, `fileCheck`, `fileLoad`, the `...Check`. Boot steps: slotCheck, fileCheck, fileLoad, errorProc;
  members: `m_Step` 0xF0, `m_SubStep` 0xF4, `u8` 0xF8 = less than 150 clusters free. The class still stands in `cMcSave.h`. `#include <new>` first (`bad_alloc` begins the `.rodata`).
- What decided the matches: `setStep` stores `m_Step`, `m_SubStep`, `m_Count` in this order; `no % 32` in the shift of `isFile()`; results of the library that all give the same error still have a `case` with a body of its own each;
  `m_Error = ...` falls through into `default: setStep(STEP_ERROR)`; end of a loop as `for (;;)` with the exit first and `return`s.
- `GH_SAVE_WORK::m_Clock` was one byte too low until 27 December: try the parked functions of `cMcSys` that use it again.
- The texts of the windows are not read: `m_Mess` 1 to 25 and `m_Error` have no enumerators yet. Open in `cMcSys`: `DispInit`, `GetNewFile` (compares the seven numbers of the clock as one u64) not begun, the others in `process/parked/cMcSys/`.
