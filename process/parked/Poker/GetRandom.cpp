/* 76.5%, only registers: the sum needs $s1, max $s2, min $s3 and the gold $s0. The order of the calls and of the sums is right.
   Excluded: one expression, `max - (min - 1)` as an expression (the compiler makes +1 of it). Next: lreg.py, permute.py; an inline function for the range. */
int Poker::GetRandom(int min, int max) {
    u32 seed = WorldTime.m_GlobalTime;
    int gold = CoreSave.getGold();
    u32 random = irand();
    max -= min - 1;
    seed += gold / 100;
    seed += random;
    return seed % max + min;
}
