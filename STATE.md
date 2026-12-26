# State

**Where we are: 63.41% (27 December 2026, 00:00 UTC): mass work.** 4,700 of 6,348 functions in C++, 1,610,672 of 2,540,208 bytes. `tools/verify.sh` passed at the end: 82 of 82 files identical; 0 violations, 14 FAKE places.
The user ended the session; no agent runs, all 12 lanes are clean, nothing is unlanded. In a new chat "continue" is enough.

**Next steps**
1. `tools/lane.sh sync N` for all lanes, then launch the twelve parts of `process/queue.md` at once. **Lane 6 lands the border of `Poker` first**, before lane 8 touches that file.
2. Refill each lane from the reserve as soon as it reports. Untouched files and rooms first, parked functions last.
3. At the first checkpoint: start `tools/propagate.py` again and read what it lands (the result of its run in this session was not looked at); read three landed functions as a reviewer (`process/playbook.md` §5).
4. Seven wrong leftovers that the build names (they do not touch the hashes): `ColiseumBattle` after `SetMess` (an unused `cVec::magnitude()`), `Quaternion_2`, `cEm00` after `getDamageTake`, `espEmitter` (2), `espWork`, `objScroll`; each stands with the lane that has the file.
5. `fpuFraction` is not decided (`process/leads/asm_conv_review.md`): no full match shows it yet. Until then it is not allowed.

**Speed**: 26.98% of the game (685 KB) in 1 hour 45 minutes with twelve lanes, about 390 KB per hour, twice the average of the days before. Reasons: commands on a fast copy, joined landings, drafts by script, untouched files first.
Per agent 2 to 37 KB, about 12 on average. Best: whole untouched files (37 KB, 30 KB, 26 KB), large states of `cEm00` with `em_short.py` (34 KB, 22 KB), rooms (23 KB). Worst: agents that began with parked or half-finished large functions (1 to 4 KB).

## What is known (measured during the set-up)

- Main program `SLUS_215.03` (3,607,008 bytes) and 81 modules from `_DATA.AFS`: `Event`, `McPort`, 79 rooms `r000` to `r806`; hashes in `config/checksums.sha1`.
- Main: game 0x100280-0x30a2b0, Sony's vector library 0x30a2b0-0x30ac40, game 0x30ac40-0x31da48, runtime and CRI 0x31da48-0x372c80, the
  game's own sound code (`Sde...`, counted as game) 0x372c80-0x3874c0, libstdc++, Sony SDK and newlib to the end. Libraries stay assembly and do not count.
- **Main was dead-stripped by the linker**: unused functions are gone, in units of 8 bytes, so odd ones leave their last word (1,295 such leftovers);
  inline and template functions stand in `.text` with the first file that has them; literals of removed functions stay. The modules are not stripped.
- **Names**: 2,643 proven names in `config/symbols.csv` (about 1,050 game functions; column `from`: the game's or ours). Classes: `process/notes/class_tree.csv` (326, with base, table, constructor), virtual functions:
  `process/notes/virtuals.csv` (327 of the 617 without a name in the game have one of ours). That code is the same as a named function of a module proves no name.
- **File borders**: `config/units.csv`, 375 files (350 with code), 63 starts are guesses with their range in the column `between`; starts in `.data` and `.bss` are guesses. How they were found: `process/leads/units.md`. No source paths in main.
- Without any vector code: 94 files of main (267,844 bytes) and 407 of the 532 KB of the modules; the parts S and R of the queue take these first.
- 855 library functions are named; 123 names are only likely (`process/notes/library_names.csv`).
- 39 functions have more than 1,000 instructions (292 KB together), the largest 5,891.
- Relocation order of the modules: solved (`tools/mkrel.py`, `nearest_lo`); all 81 are identical.
- Compiler: **proven**: SN GCC 2.95.3 build 1.36, unchanged, `-O2 -G0 -fno-exceptions -fbyte-bool` for main, sound and modules, main also with `-g -fno-static-dtors`, its sound code with neither (that explains the `nop` in front of its divisions); `classFADE` is `-O0` (`docs/compiler.md`).
  Globals that the game reads again after a store to a member (**decided** 25 December 2026, `docs/compiler.md`): the compiler stays unchanged, since every place has a natural form that gives the game's code. Pointers: `inline T *&X() { return g_X; }`, used as `X()->`.
  Numbers: members of one object where neighbours are used together, else an inline function that returns a reference. The changed copy would explain the same with plain variables; nothing in the game separates the two.

- The game uses the C++ library of GCC 2.95 (`std::string`, `std::vector`: sound test menu, 41 rooms); no compiler package has its headers. They are in the public GCC 2.95.3 release (ftp.gnu.org). The user was asked for the download and has not said yes:
  do not download it and do not ask again unless they bring it up.

## Decisions

- The app task that writes "continue" every 30 minutes (`process/playbook.md` §6): the user was asked once and has not answered; do not ask again, do not create it.

- Every distinct game function counts once, main and modules together. Every lane lands its own work.
- Since 26 December 2026: parts of 20 to 30 KB, near-copies of finished functions first, headers before the parts that need them (`process/playbook.md` §4). Agents stop at 240,000 to 300,000 tokens of context; `.claude/hooks/agent_guard.py` enforces it and refuses waiting loops.

## Approvals by the user

| what | state |
| --- | --- |
| Publishing on GitHub, every landing at once | allowed |
| Compiler builds in `tools/compilers/` | there already, nothing to download |
| Other builds of the same compiler from the public collection `decompme/compilers` (`tools/get_compilers.sh --candidates`) | allowed; all seven are there |
| A changed copy of the compiler (`tools/late_loads.py`) | allowed, on the strict terms of `CLAUDE.md` §4; not in use |
| Small assembly helpers that the original programmers wrote themselves | allowed, only when certain: the four conditions of `CLAUDE.md` §4. In use: the operations of `include/vu0.h`, the constructor (27 December 2026, by the user) and `operator-` of `include/vec.h`, `fpuSqrt`, `ftoi`, `fpuTruncate` and `fpuAbs` of `include/fpu.h` (reviews: `process/leads/asm_vec_review.md`, `asm_rare_review.md`, `asm_sqrt_review.md`, `asm_conv_review.md`). Not allowed: the inline product of two matrices, `itof`, `sortMinMax`; open: `fpuFraction`, `abs.s` |

## Progress log (one line per checkpoint)

- 2026-12-25: set up; 82 of 82 files identical from assembly.
- 2026-12-25: 0.327%, 72 functions; vector operations decided (six small helpers, reviewed); first headers of the class chain; near-copies land by themselves.
- 2026-12-25: 4.0%, 573 functions; `-g` found (main without its sound code), square root decided, compiler stays unchanged; families of objects done by script.
- 2026-12-25: 7.6%, 961 functions; `bool` has one byte (`-fbyte-bool`, unchanged compiler, 576 places explained); `a - b` of `cVec` in its real form; near-copies tool only at checkpoints.
- 2026-12-25: 9.45%, 1,192 functions; number added to a vector, product of two vectors and copy of a matrix decided after a review; enemy manager half done.
- 2026-12-25: 12.28%, 1,488 functions; `-fno-static-dtors` found (main without its sound code); header for drawing packets; `cObj`, `cEvent`, `cEmWrap` complete; the frame of `cEm00` begun.
- 2026-12-26: 16.77%, 2,053 functions; `ftoi` and `fpuTruncate` decided after a review; `cDamageUnit`, `cSceAtManager`, `cSaveManager`, `cEm00` begun or nearly whole; pace measured: agents were stopped too early and the parts were too small, both changed.
- 2026-12-26: 36.43%, 3,374 functions; most of the day's gain from `pl00`, `cEm00`, the objects, the cockpit and the `Event` module; drafts of the states nearly final by script; commands work on a fast copy, landings are joined; `sortMinMax` stays not done (`INCLUDE_INLINE`), it is no assembly helper.
- 2026-12-27: 63.41%, 4,700 functions; `fpuAbs` and the constructor of `cVec` decided; `dbObj`, `ColiseumBattle`, the cameras, `cSubScrMap`, `cMcLoad`, 14 rooms and the largest functions of `cEm00` and `pl00` (22.5, 21.9 and 10.8 KB); the constant that held up the filters is explained.
