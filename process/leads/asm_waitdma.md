# `cMoviePlayer::WaitDma` (0x2d4da0, 40 bytes): the test of the DMA controller

- The game: `sync`, then a loop of `nop` (4), `bc0f` to its own start, two `nop`, `jr ra`.
- `bc0f` branches on the condition signal of coprocessor 0 (all channels that D_PCR names are done). The compiler has no pattern for a coprocessor 0 branch, and no C++ expression stands for this signal.
- Only place in the game's own code found so far; the caller is `CopyBlock` (matches with a plain method without arguments). A second place was not looked for: search the words 0x4100xxxx in main and the modules.
- Not decided: it stays `INCLUDE_ASM`.

## Study of 31 December 2026: it matches. Waits for a second agent

- Own scan of all words of the code of main and the 81 modules: `bc0f` stands **here and nowhere else**, also not in the libraries; `bc0t` nowhere.
- `process/parked/cMoviePlayer/WaitDma__12cMoviePlayer.cpp` matches, 10 of 10: `"sync; 0: bc0f 0b; nop"`. **The four `nop` in front of the branch are not written by anyone**: the assembler fills up loops that are too short to 6 instructions. Written out they
  give the same bytes. Without the last `nop` one instruction is missing (90%).
- C++ compiled in its place, waiting for a flag of the DMA: `D_STAT & D_PCR` (2 forms) 18.2 and 12.0%, `D_STAT` 31.3, `D9_CHCR` 31.3, `do .. while (D8_CHCR & 0x100)` 50.0; an empty counting loop 60.0. No `bc0` among the texts of `cc1plus`.
1. The game shows it: **holds** by the instruction, which the compiler never makes; **not** by repetition, it is a single place.
2. C++ was tried: **holds**.
3. A second agent: **open**.
4. Nothing more inside: **holds** (3 instructions), but nothing is around them either: the whole function is the block. So it fits better into the list of the functions that are as a whole assembly, reported apart, than into the percentage.

## Second review (31 December 2026, a fresh agent that tried to refute it): the block stands, as a whole function

- Own scan for every branch of coprocessor 0: this one place, also none in the libraries. The match is repeated (10 of 10). With the four `nop` written out, with all of it under `.set noreorder`, or as two blocks: the same; without `sync` or without the last `nop` 90%.
- No C++ around it, and no text `bc0` in the compiler: nothing to refute it with. Condition 1 holds by the instruction only, not by repetition.
1 **holds in part** (one place), 2 **holds**, 3 **not refuted**, 4 **holds**: `"sync; 0: bc0f 0b; nop"`. It belongs to the functions that are reported apart, not to the helpers.

### In the source (31 December 2026)
Whole block in `src/cMoviePlayer.cpp`, listed in `WHOLE` of `tools/check_rules.py`, counted apart.
