# `sync; ei` at the end of an interrupt handler

The instructions: `sync` and `ei`, next to each other, as the last thing in front of the epilogue.
In the game's own code: `VSyncHandler` (0x30b148, handed to `sceGsSyncVCallback`) and `TimerHandler` (0x30d190, handed to `AddIntcHandler` for timer 0): all handlers of main, and no other function of main has `ei`.
In the libraries (`asm/lib2.s`, `crt0`) `ei` stands more than ten times, always in functions that switch interrupts.
Why C++ cannot give them: the compiler has no pattern that makes `ei`, and it makes no `sync` by itself.
Public documentation: the console's development headers have a macro for the end of a handler (`ExitHandler()`) with just these two instructions; every handler has to end with it.
What it would be: one macro in `include/eekernel.h`, used in these two functions (436 bytes); everything around it is C++.
Not checked yet: the modules, and a second agent that tries to refute it.
