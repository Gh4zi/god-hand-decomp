# `cMoviePlayer::WaitDma` (0x2d4da0, 40 bytes): the test of the DMA controller

- The game: `sync`, then a loop of `nop` (4), `bc0f` to its own start, two `nop`, `jr ra`.
- `bc0f` branches on the condition signal of coprocessor 0 (all channels that D_PCR names are done). The compiler has no pattern for a coprocessor 0 branch, and no C++ expression stands for this signal.
- Only place in the game's own code found so far; the caller is `CopyBlock` (matches with a plain method without arguments). A second place was not looked for: search the words 0x4100xxxx in main and the modules.
- Not decided: it stays `INCLUDE_ASM`.
