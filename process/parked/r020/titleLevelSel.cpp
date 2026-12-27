/* r020 0x2060 cR020::titleLevelSel, 79.6%, 565 of 578 instructions.
   It is titleGameSel with m_LevelId[no][line] in place of ID + no * 3; solve SetPos_LevelID first, both hang on how that number is read.
   The game reads [i][0] through a pointer of its own and [i][1], [i][2] as -4 and 0 from a second one; ours has three.
   What helped: getLevelWork(no, line), setDispLevel (69 to 77%), setIdScale and setIdAlpha (to 80%). */
void cR020::titleLevelSel() {
    int i;

    switch (m_Rno2) {
    case 0:
        SetPos_LevelID(m_Level);
        m_Id.setDispFamily(ID_LEVEL, true);
        for (i = 0; i < LEVEL_NUM; i++) {
            if (i == m_Level) {
                m_LevelAng[i] = 0.0f;
            } else {
                m_LevelAng[i] = 0.0f;
            }
            setDispLevel(i, LINE_NORMAL, true);
            setDispLevel(i, LINE_LIGHT, true);
            setDispLevel(i, LINE_MOVE, false);
        }
        m_Timer = 0;
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case 1:
        m_LevelOld = m_Level;
        for (i = 0; i < LEVEL_NUM; i++) {
            if ((isHardOpen() || m_Level != LEVEL_HARD) && m_Level == i) {
                m_LevelAng[i] += 3.5f;
                if (m_LevelAng[i] > 160.0f) {
                    m_LevelAng[i] = 15.0f;
                }
            } else {
                m_LevelAng[i] += 1.0f;
                if (m_LevelAng[i] > 15.0f) {
                    m_LevelAng[i] = 15.0f;
                }
            }
        }
        if (Sys.m_Key.m_Onon & KEY_CURSOR_LEFT) {
            m_Level--;
            if (m_Level < 0) {
                m_Level = LEVEL_NUM - 1;
            }
            Snd.SeCall(SE_BLK_0, 0x161, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Onon & KEY_CURSOR_RIGHT) {
            m_Level++;
            if (m_Level >= LEVEL_NUM) {
                m_Level = 0;
            }
            Snd.SeCall(SE_BLK_0, 0x161, -1, -1, 0, 0);
        } else {
            if (++m_Timer > 3 && (Sys.m_Key.m_Push & KEY_TITLE_DECIDE)) {
                if (!isHardOpen() && m_Level == LEVEL_HARD) {
                    Snd.SeCall(SE_BLK_0, 0x15E, -1, -1, 0, 0);
                } else {
                    m_LevelAng[m_Level] = 90.0f;
                    setRno(m_Rno0, m_Rno1, 5, 0);
                }
                break;
            }
            if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
                m_Id.setDispFamily(ID_LEVEL, false);
                setRno(m_Rno0, TITLE_GAME_SEL, 0, 0);
                Snd.SeCall(SE_BLK_0, 0x15E, -1, -1, 0, 0);
                break;
            }
        }
        if (m_LevelOld != m_Level) {
            for (i = 0; i < LEVEL_NUM; i++) {
                setDispLevel(i, LINE_NORMAL, false);
                setDispLevel(i, LINE_LIGHT, false);
                setDispLevel(i, LINE_MOVE, true);
                if (i == m_LevelOld) {
                    setIdAlpha(m_LevelId[i][LINE_MOVE], 80);
                    setIdScale(m_LevelId[i][LINE_MOVE], 1.0f);
                } else {
                    setIdAlpha(m_LevelId[i][LINE_MOVE], 48);
                    setIdScale(m_LevelId[i][LINE_MOVE], 0.72f);
                }
            }
            if (getLevelWork(m_Level, LINE_NORMAL)->m_X < getLevelWork(m_LevelOld, LINE_NORMAL)->m_X) {
                m_MoveX = 40.0f;
            } else {
                m_MoveX = -40.0f;
            }
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case 2:
        for (i = 0; i < LEVEL_NUM; i++) {
            if (i != m_LevelOld) {
                getLevelWork(i, LINE_MOVE)->m_X += m_MoveX;
            }
        }
        getLevelWork(m_LevelOld, LINE_MOVE)->m_ScaleX += 0.15f;
        if (getLevelWork(m_LevelOld, LINE_MOVE)->m_ScaleX > 1.2f) {
            SetPos_LevelID(m_Level);
            for (i = 0; i < LEVEL_NUM; i++) {
                if (i == m_Level) {
                    setDispLevel(i, LINE_NORMAL, false);
                    setDispLevel(i, LINE_LIGHT, false);
                    setDispLevel(i, LINE_MOVE, true);
                    setIdScale(m_LevelId[i][LINE_MOVE], 1.2f);
                } else {
                    setDispLevel(i, LINE_NORMAL, true);
                    setDispLevel(i, LINE_LIGHT, true);
                    setDispLevel(i, LINE_MOVE, false);
                }
            }
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case 3:
        getLevelWork(m_Level, LINE_MOVE)->m_ScaleX -= 0.15f;
        if (getLevelWork(m_Level, LINE_MOVE)->m_ScaleX < 1.0f) {
            setDispLevel(m_Level, LINE_NORMAL, true);
            setDispLevel(m_Level, LINE_LIGHT, true);
            setDispLevel(m_Level, LINE_MOVE, false);
            for (i = 0; i < LEVEL_NUM; i++) {
                setIdScale(m_LevelId[i][LINE_MOVE], 1.0f);
            }
            setRno(m_Rno0, m_Rno1, 1, 0);
        }
        break;
    case 5:
        if (++m_Timer > 5) {
            setRno(m_Rno0, TITLE_EXIT, 0, 0);
        }
        break;
    }
    if (isHardOpen()) {
        setDispId(11, false);
        setDispId(12, false);
        setDispId(13, false);
    } else {
        setDispId(38, false);
        setDispId(39, false);
        setDispId(40, false);
    }
}
