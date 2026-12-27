/* r020 0x36E0 cR020::SetPos_LevelID, 94.6%, 111 of 110 instructions.
   The pointer to m_LevelId ($s0 = this + 0x58, read at -8, -4, 0) is right with getLevelWork; the loop counts up, the game's counts down.
   With `int *id = m_LevelId[i];` in the body the loop counts down, but the pointer begins at 0x50 (93.6%): one of the two forms has to give both.
   Excluded: a struct for the row, a flat array, a getter for the number, u32 i, permute.py (3 minutes). */
void cR020::SetPos_LevelID(int no) {
    int x[LEVEL_NUM][LEVEL_NUM] = {
        {-3, -192, 188},
        {188, -3, -192},
        {-192, 188, -3}
    };
    f32 scale[LEVEL_NUM][LEVEL_NUM] = {
        {0.8f, 0.6f, 0.6f},
        {0.45f, 0.8f, 0.45f},
        {0.6f, 0.6f, 0.8f}
    };

    for (int i = 0; i < LEVEL_NUM; i++) {
        m_LevelAng[i] = 15.0f;
        getLevelWork(i, LINE_NORMAL)->m_X = x[i][no];
        getLevelWork(i, LINE_LIGHT)->m_X = x[i][no];
        getLevelWork(i, LINE_MOVE)->m_X = x[i][no];
        getLevelWork(i, LINE_NORMAL)->m_ScaleX = scale[i][no];
        getLevelWork(i, LINE_LIGHT)->m_ScaleX = scale[i][no];
        getLevelWork(i, LINE_MOVE)->m_ScaleX = scale[i][no];
    }
}
