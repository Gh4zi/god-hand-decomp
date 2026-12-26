# `process/tools/draft.py`: how it works, what is open

Four files: `stabs.py` reads the types as the compiler itself writes them (`-gstabs+`: members with offsets, methods, places in the virtual table, enumerators), `draft_types.py` finds the headers that the callees
and variables need and writes the declarations for m2c, `draft_m2c.py` changes m2c (the inline functions of `vu0.h` become one instruction each, calls and members are written as C++), `draft_text.py` turns the text into C++ (vectors, locals, `for`, jumps).

`--unit X --test` drafts the finished functions of X again and compares: the measure for each change. State on 26 December 2026 (match without a touch / functions):
cOm05 3/4, cOmDoor 7/19, cOmGlass 7/11, cBgm 13/25, cCockEmBar 4/5, cEm32 6/23, cEvent 20/70, cObjBase 1/1, cCollisionUnit 5/71 (29%, 105 compile).

Open, by how often it stops a function (`grep "does not compile" build/...`; run some units and count):
- the call through a table of member functions (`R0_func`, `R1_func`): `saved_reg_s1`, `sp + temp`; the table is a local copy of data, the entries are {delta, index, function};
- functions that return a `cVec` by value (hidden pointer in `$a0`): `getWorldTranslation`, `getLockOnPos`; prototype and arguments are shifted by one;
- templates and classes inside of classes (`cCollisionUnit`, `cEvent`); `(bitwise ..)`; pointers `void *` with `unk..`;
- locals: a `temp_` that is only a member (`temps()` keeps it when a call stands between); early `return`s first; `bitOn` in place of `|= 1`;
- `vtbl` of an object whose class is only a stand-in; modules (`--unit modules/r206 --image r206`) were not tried;
- not merged yet: the repairs "by hand after the draft" of `enemies.md` and `player.md` (motions: `DATA()`, `setRno`, kinds in `switch`es); they live in `em_draft.py` and `em_post.py`, which work on m2c's plain text.
