# Wrong leftovers that are still there

- `ColiseumBattle` and `Quaternion_2` (`27bd0010`, `cVec::magnitude`, called by `cVec::normalize`): 30 other files that call it have the word, the game has none here. Both stand directly in front of a file
  that has only its text `bad_alloc` left (`literals_42bf20`, `literals_41f080`), the others do not. So the end of these two files is the place to look at, not the functions. Nothing to add or take away.
- `espEmitter`, last word: `27bd0020` in the game, `magnitude` (`27bd0010`) in ours: a function of eight bytes more frame in its place, or another function that calls it.
- `espEmitter`, `espWork` after the type functions: the inline methods of `espBase` in the game's order are the list that the tool prints; ours has fewer (`0002102b` = `return x != 0;`, `ac82011c` = a setter of 0x11C).
- `file_31d6e8`: the game has no written out `allocate`, `deallocate`, `_S_round_up` of the two allocators, only one word `27bd0070` behind the initialiser.
- `cMoviePlayer` (`27bd0070 27bd0030`): `_S_chunk_alloc` and `_S_refill` of the allocator, which the game has in `file_31d6e8`; the sound files have the same two (below), because their inline functions have
  sections of their own (no `-g`, `tools/cc.py`). Not looked at: whether this file is without `-g` too, or takes `std::string` from another header.
- `cOmBase` after `__tf7cOmBase`: one setter (`sh` to 0x5F4) too many.
- **To decide: the seven sound files** (`sde_dir`, `sde_testmenu`, `sde_adx`, `sde_adxt`, `sde_afs`, `sde_aix`, `sde_acx`). The source is right, our tools are not: these files are compiled without `-g`, so their inline
  functions have sections of their own, which the game has behind the libraries (`_vt$4cAdx` 0x3bafe0, `clone` 0x3bb058 to `rfind` 0x3bbec0). The tools put them into `.text`, where they leave words.
  `process/leads/leftovers_sound.patch` (`cc.py`, `deadstrip.py`, `split.py`) mends it: all seven are gone, a full check passed with the files identical. It is not in, because the test of the tools
  "an inline function that the game does not have is an error" fails with it: the test takes a sound file, and with the patch such a function is taken out there without an error, as in all other files of main. Whether that
  is accepted, and the test then takes another file, is for the main session. Functions that the game does have are still compared word by word.
