# `sync; ei` at the end of an interrupt handler

The instructions: `sync` and `ei`, next to each other, as the last thing in front of the epilogue.
In the game's own code: `VSyncHandler` (0x30b148, handed to `sceGsSyncVCallback`) and `TimerHandler` (0x30d190, handed to `AddIntcHandler` for timer 0): all handlers of main, and no other function of main has `ei`.
In the libraries (`asm/lib2.s`, `crt0`) `ei` stands more than ten times, always in functions that switch interrupts.
Why C++ cannot give them: the compiler has no pattern that makes `ei`, and it makes no `sync` by itself.
Public documentation: the console's development headers have a macro for the end of a handler (`ExitHandler()`) with just these two instructions; every handler has to end with it.
What it would be: one macro in `include/eekernel.h`, used in these two functions (436 bytes); everything around it is C++.
Not checked yet: the modules, and a second agent that tries to refute it.

## Study of 31 December 2026: both functions match with the macro. Waits for a second agent

Own scan of every word of the code of main and the 81 modules for `ei`, `di`, `sync`, `sync.p` and all instructions of coprocessor 0: **the modules have none**. In main `sync; ei` stands in the two handlers and 9 times in 7 functions of the libraries
(0x397780, 0x39bff8, 0x39c140, 0x3b0d20, 0x3b2708, 0x3b3f08, 0x3b6e78: compiled code with the pair as the last thing in front of the epilogue or a return). `ei` alone: 0x100228, 0x3b0410, 0x3b0428, 0x3b63fc, all libraries.
`AddIntcHandler` has two callers (`initTimer` and the library function `sceGsSyncVCallback`, called once, by 0x30b298): these two handlers are all that the game registers in this way.

`process/parked/main/TimerHandler__Fi.cpp` (100 bytes) and `VSyncHandler__Fi.cpp` (336 bytes) match completely with `#define ExitHandler() __asm__ __volatile__("sync\n ei")`. The same result with two `__asm__`, with a `"memory"` clobber, as an inline function: which of these it was cannot be seen.
Without the macro: 56.0 and 83.3%, 2 instructions too few.
1. The game shows it: **holds** (`cc1plus` has no text `ei` or `sync`; the pair in 2 functions of the game and 7 of the libraries).
2. C++ was tried: **holds** (nothing in C++ stands for these two; all around them is C++ and equal).
3. A second agent: **open**.
4. Nothing more inside: **holds**. It belongs into `include/eectrl.h`, list `CONTROL` of `tools/check_rules.py`, and `README.md`.
Found on the way: `TimerReset` is `volatile int` (also in `cMovie.cpp`); `func_002CA690` is called with `&Snd`; `VSyncHandler` reads `VSyncCount` once without use.

## Second review (31 December 2026, a fresh agent that tried to refute it): it stands

- Own scan: 15 `ei` in main, none in a module; in the game's own code only these two, both with `sync` in front. `cc1plus` has neither instruction among its texts.
- Both matches repeated (25 of 25, 84 of 84; the declaration `void func_002CA690(cSnd *);` has to be added in front of the drafts). One or two `__asm__`, `sync.l`, `"memory"`, an inline function, without `__volatile__`: all match. Only `ei`: 96.0 and 98.8; nothing: 56.0 and 83.3.
- **The public macro of the console's development kit explains it**: `ExitHandler()`, for the end of an interrupt handler, is exactly `sync` and `ei`. So it is no invention of the game's programmers, and nothing contradicts it.
1 **holds**, 2 **holds**, 3 **not refuted**, 4 **holds**. Smallest text: `#define ExitHandler() __asm__ __volatile__("sync\n ei")`.

### In the source (31 December 2026)
Allowed; the macro stands in `include/eekernel.h`, beside `AddIntcHandler`. Both handlers match and are in `src/main.cpp`. 0x2ca690 is a method of `cSnd` (it gets `&Snd` and does not read it): `execIntr`.
