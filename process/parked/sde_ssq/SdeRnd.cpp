/* 86.4%, only registers: rnd needs $v0 and ret $a0, ours has them the other way round (3 places). The three loads of m_Rnd (lh, lhu, lhu) are right: (short), a 16 bit sum, and the test.
   The value in the `if` has to be made in two steps, else the compiler writes movz in place of the branch. Excluded: types and order of ret and rnd, 4 minutes of tools/permute.py. Next: another return type of the function. */
unsigned char SdeRnd() {
    SDE_SYSTEM_WORK *sys = &Sde_system;
    short x = (short)sys->m_Rnd * 3;
    unsigned short lo = sys->m_Rnd + (x >> 8);
    int hi = (x >> 8) & 0xFF;
    lo &= 0xFF;
    int rnd = lo | (hi << 8);
    int ret = rnd;
    if (sys->m_Rnd == (short)rnd) {
        rnd = sys->m_Rnd;
        rnd++;
    }
    sys->m_Rnd = rnd;
    return ret;
}
