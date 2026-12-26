/* r305 0x1a0 R305Init, 192 of 198 instructions, 70.2% (70.7% with u32 i).
   Stuck: the loop. The game moves 0.0174, 0.01 and 1.0 into $f24, $f23, $f22 in front of it and has i, i * 0x90 and the address in atNo as three
   counters; ours leaves the constants in the loop and multiplies i * 0x90 ($s1) in each round. Everything else follows from that.
   The game also loads the upper half of pRoom's address anew for the second and third setStat, ours keeps one register.
   Excluded: if (unit) in place of continue, while, do, i++ in both arms, a pointer or a reference to the dog, pRoom without Room(),
   angle and scale as locals, bitOn or |= without setStat, the size from sizeof, pos outside of the loop.
   tools/loops.py: our loop has 78 instructions, 68 in the second run; the three numbers live for one instruction with savings 1 and stay, 144 too.
   Next: what makes them live longer or be used twice, or the loop shorter (an inline function of the dog that takes degrees and percent, a
   smaller setStat). All else of the file matches. */
void R305Init() {
    Room() = new cR305;
    const u32 atNo[DOG_NUM] = {2,  3,  4,  5,  6,  7,  8,  9,  10, 11, 12, 13, 14, 15,
                               16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28};
    for (int i = 0; i < DOG_NUM; i++) {
        cSceAtUnit *unit = g_SceAt.getUnit(atNo[i]);
        if (!unit) {
            continue;
        }
        cVec pos;
        g_SceAt.getCenterPos(atNo[i], pos);
        Room()->m_Dog[i].Create(pos, unit->m_Dir * 2 * (PI / 180.0f), 1.0f - (int)(Rnd() % 20) * 0.01f, Rnd() % cOm71::COLOR_NUM);
        Room()->m_Dog[i].setStat(cOm71::STAT_CHK_GROUND);
        Room()->m_Dog[i].setStat(cOm71::STAT_CHK_WALL);
        Room()->m_Dog[i].setStat(cOm71::STAT_CHK_SOLID);
    }
    g_SceAt.AtDataSet_exec(AT_MESS, -1, (void *)taskMess, 0, AREA_TRG_NONE);
    Sce()->taskExec(taskMessEnd, -1);
}

