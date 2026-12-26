# `process/tools/draft.py`: how it works, what is open

Six files: `stabs.py` reads the types as the compiler itself writes them (`-gstabs+`: members with offsets, methods, places in the virtual table, enumerators), `draft_types.py` finds the headers that the callees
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

Since 27 December 2026, second part (`draft_shape.py` is new; a file takes 5 to 20 s in place of 40 to 80). Before / now, compile, matches, mean score: `r604` 6, 0, 15.5 / 13, 9, 73 of 16; `cOmItem` 13, 7, 49 / 18, 8, 65 of 21;
`espEmitter` 24, 9, 35 / 27, 11, 43 of 42; `cModel` 8, 0, 25 / 10, 3, 35 of 19; `cMessage`, untouched and without a header for its classes: 57 of 88 compile, 22 match. What it does now:
- frame: an address that goes to a function gives the place its class (`o0`, `v10`, `m40`, also a `cEmWrap o0[] = {1, 2, 3}`); vectors where a matrix of another block stands; other places get the type that m2c finds;
- a function that returns a `cVec` by value, an argument by value with a copy constructor, virtual calls through the first argument;
- loops of labels and `goto`, walks along a list, `p++` beside a counter: `a[i].x`; the first test in front of a loop goes; `a + 0.01f` in front of `do`: `while (a < 1.0f) { a += 0.01f; .. }`;
- `bitOn(Sys.m_StopFlag, 61)`, `bitCk`, `flagTest`; `SearchOM("name")`; one line functions of the headers (`Sce()->sleep(1)`); a function handed on is `(void *)name`; `a == b` of two vectors.
A place of `Sys` behind 0x550 had the name of the place 0x10 before it (a bit field of `sceGsDBuffDc`): right now.

Open, by how often it stops a function (`DRAFT_WHY=1` prints the line of each error; run some units and count):
- a file with several classes: every function without a name is taken for a method of the class of the file. Take the class of the named functions around it, and `abi.is_static()` when `this` is only used as a number;
- virtual functions that the header does not declare: `FIELD(s32, FIELD(void *, x, 240), 36)(..)`. Declare them, the slots stand in `virtuals.csv`; the draft is right then;
- a matrix in the frame that only `int` numbers fill;
- an array of objects of 4 bytes and more behind a pointer: `espWork` runs through `g_EspCornerQ + 0x18` because the variable beside it has no name; name the variable first, then draft;
- not begun: the call through a table of member functions (`R0_func`, `R1_func`): `saved_reg_s1`, `sp + temp`; the table is a local copy of data, the entries are {delta, index, function};
- templates and classes inside of classes (`cCollisionUnit`, `cEvent`); `(bitwise ..)`; pointers `void *` with `unk..`;
- early `return`s: `if (x == 0) { return 0; }` first (`beqzl` or a second `return` in the game); a chain of `<=` and `==` that is a `switch`;
- `vtbl` of an object whose class is only a stand-in;
- not merged yet: the repairs "by hand after the draft" of `enemies.md` and `player.md` (motions: `DATA()`, `setRno`, kinds in `switch`es); they live in `em_draft.py` and `em_post.py`, which work on m2c's plain text.
