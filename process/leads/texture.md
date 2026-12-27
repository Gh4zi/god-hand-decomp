# `texture` (0x1506f0 to 0x152448): five functions of `cVram` are open

The class, the packets and the kinds of files stand in `include/texture.h` (names ours). The five are in `process/parked/texture/`, each with what is excluded and the next idea:
`beginFrame` (97.8%, one constant one store too early), `loadPack` (94.8%, two saved registers exchanged), `loadSet` (88.4%), `searchTexNo` (82.6%), `sendImage` (75.2%).
- `loadPack`: `__muldi3` comes from a product of `CBP` with a variable or parameter that is 4, not with the number itself.
- `cTex0` has its constructor at 0x2d5070 and probably `getTex0Size` (0x2d5080) as a method; that file has no source yet.
- `findPack` searches 256 places in `TexWork`, which has 250.
