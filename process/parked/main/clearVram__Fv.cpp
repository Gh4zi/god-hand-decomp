/* 95.31%, only order: `$s1 = 0` (dbp) stands in front of the three `lui` for width, w, h, in the game behind them (as if the loop pass had made it from `i * 4`); at the top `$s0 = 0x3FF` comes one store too early.
   Proven: p = ClearImage in a local, size s64, dbp set only when the loop is entered (`if` + `do`; a plain `for` with dbp in front: 92.19%). Excluded: dbp = i * 4 and i * width in all types (the whole shift is reduced),
   the first loop in six forms, permute.py for 5 minutes, 170 more (types of dbp, helpers for the transfer with int and const int &, the first loop with a pointer).
   In both loops the register that counts is set behind the constants that go out of the loop. Next: what keeps `i * 4` and the shift for the s16 parameter apart in the first loop pass. */
void clearVram() {
    sceGsLoadImage image;
    int i;
    s64 size = 0x400000;
    for (i = 0; i < (int)sizeof(ClearImage); i++) { ClearImage[i] = 0; }
    int width = 4; int w = 16; int h = 16; u8 *p = ClearImage; 
    i = 0; if (i < size >> 8) { int dbp = 0; do {        sceGsSetDefLoadImage(&image, dbp, width, SCE_GS_PSMCT32, 0, 0, w, h);
        FlushCache(WRITEBACK_DCACHE);
        sceGsExecLoadImage(&image, (u128 *)p);
        sceGsSyncPath(0, 0);
        dbp += 4; i++; } while (i < size >> 8); }
}
