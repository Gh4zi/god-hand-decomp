/* 98.5%, registers at two places: the constant 1 for the shift in isFile() is $a2 in the game, $a0 in ours. setProgressCheck has the same cause (there 1 is taken out of the loop first).
   Excluded: 20 spellings of the last line of isFile(); for both "u32 bit = 1 << (no % 32)" in front of the access is the best. */
/* GUESS: the name. A clock as one number, the later one is the greater */
#define CLOCK_NUMBER(clock) \
    ((u64)(clock).year << 40 | (u64)(clock).month << 32 | (u64)(clock).day << 24 | (u64)(clock).hour << 16 | \
     (u64)(clock).minute << 8 | (u64)(clock).second)

int cMcSys::GetNewFile() {
    int no = 0;
    for (int i = 0; i < FILE_NUM; i++) {
        if (isFile(i)) {
            if (CLOCK_NUMBER(m_NewClock) < CLOCK_NUMBER(GetInfoDataAddr(i)->m_Clock)) {
                m_NewClock = GetInfoDataAddr(i)->m_Clock;
                no = i;
            }
        }
    }
    return no;
}
