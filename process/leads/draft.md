# `process/tools/draft.py`: how it works, what is open

Five files: `stabs.py` reads the types as the compiler itself writes them (`-gstabs+`: members with offsets, methods, places in the virtual table, enumerators), `draft_types.py` finds the headers that the callees
and variables need and writes the declarations for m2c, `draft_m2c.py` changes m2c (the inline functions of `vu0.h` become one instruction each, calls and members are written as C++), `draft_text.py` turns the text into C++ (vectors, locals, `for`, jumps).

`--unit X --test` drafts the finished functions of X again and compares: the measure for each change. State on 26 December 2026 (match without a touch / functions):
cOm05 3/4, cOmDoor 7/19, cOmGlass 7/11, cBgm 13/25, cCockEmBar 4/5, cEm32 6/23, cEvent 20/70, cObjBase 1/1, cCollisionUnit 5/71 (29%, 105 compile).

Measured on open files (27 December 2026), what compiles / open, matches, mean score with 0 for what does not compile:
before `Quaternion_2` 2/27, `cModel` 4/19, `cOl40` 0/30, `cOmItem` 4/22: 10 of 98, 2 matches, 8.4; `espWork` and `espEmitter` stopped with an error.
now `Quaternion_2` 14/27, 2, 27; `cModel` 8/19, 0, 25; `cOl40` 25/30, 20, 75; `cOmItem` 14/22, 8, 51: 61 of 98, 30 matches, 47; `espEmitter` 24/42, 9, 35; `espWork` 37/82, 10, 24.
Finished files are as before (cOmDoor 7, cOmGlass 7, cBgm 13).

How a draft of an open file comes to compile:
- `FIELD(type, object, offset)` stands where the class has no member yet (its line `#define` is at the top of the draft). It never goes into `src/`: give the class the member.
- The parameters of a function that nobody declares are found by a first run of m2c (`signature()`); one that is read only at 0, 4, 8, 12 is a `cVec *`.
- No header: `tools/headers.py` writes one into `build/draft/`, and the drafts use it. Missing methods, constructors and destructors are added to a copy of the header; functions without a name get an `extern "C"` line.
- `draft_fix.py` answers the compiler's errors with a cast, a `const` or a declaration, up to 12 rounds for a function. `DRAFT_WHY=1` prints each error that it has no answer to, with the line.

Open, by how often it stops a function (`grep "does not compile" build/...`; run some units and count):
- `sp` (the start of the frame, when no vector was recognised there), `vtbl` and `UNKNOWN_OBJECT` (a virtual call whose class m2c does not know), a matrix in the frame that only `int` numbers fill;
- an array of objects of 4 bytes and more behind a pointer: `espWork` runs through `g_EspCornerQ + 0x18` because the variable beside it has no name; name the variable first, then draft;
- the call through a table of member functions (`R0_func`, `R1_func`): `saved_reg_s1`, `sp + temp`; the table is a local copy of data, the entries are {delta, index, function};
- functions that return a `cVec` by value (hidden pointer in `$a0`): `getWorldTranslation`, `getLockOnPos`; prototype and arguments are shifted by one;
- templates and classes inside of classes (`cCollisionUnit`, `cEvent`); `(bitwise ..)`; pointers `void *` with `unk..`;
- locals: a `temp_` that is only a member (`temps()` keeps it when a call stands between); early `return`s first; `bitOn` in place of `|= 1`;
- `vtbl` of an object whose class is only a stand-in; modules (`--unit modules/r206 --image r206`) were not tried;
- not merged yet: the repairs "by hand after the draft" of `enemies.md` and `player.md` (motions: `DATA()`, `setRno`, kinds in `switch`es); they live in `em_draft.py` and `em_post.py`, which work on m2c's plain text.
