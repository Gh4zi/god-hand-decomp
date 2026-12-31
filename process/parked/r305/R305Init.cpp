/* MATCH with -mvu0-use-vf0-vf15: lands together with the option; the room is complete then (17 of 17, data equal). */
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
