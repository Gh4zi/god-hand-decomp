/* r020 0x2060 cR020::titleLevelSel, 93.97%, 580 of 578 instructions.
   What decided it: for one stage (m_Level, m_LevelOld) LINE_LIGHT and LINE_MOVE are read with one index (getLevelWorkAt, no * 3 + line), in the loops with two;
   `m_ScaleX = 0.72f` written directly; the last loop with getWork(const int &); setAng with a reference in case 0. Both methods are in the class now.
   Open: 1. loop of case 1 with setIdAlpha: the game reads [i][LINE_MOVE] through the pointer 0x58, ours as 8 from the pointer 0x50 (3 registers follow from it);
   2. the loop with 3.5f: the game loads 1.0f first (the other arm first?); 3. two instructions too many in the loop of case 2.
   Excluded in the loops: getLevelWorkAt or getWork for setDispLevel, setIdAlpha, 0.72f and m_X (48 combinations). Next: 1.0f through a parameter only in one arm, the arms of 2 turned round. */
inline cIDWork *getLevelWorkAt(cR020 *p, int n) { return p->m_Id.getIDWork(p->m_LevelId[0][n]); }

void cR020::titleLevelSel() {
    int i;

    switch (m_Rno2) {
    case 0:
        SetPos_LevelID(m_Level);
        m_Id.setDispFamily(ID_LEVEL, true);
        for (i = 0; i < LEVEL_NUM; i++) {
            if (i == m_Level) {
                setAng(m_LevelAng[i], 0.0f);
            } else {
                setAng(m_LevelAng[i], 0.0f);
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
                    getWork(m_LevelId[i][LINE_MOVE])->m_ScaleX = 1.0f;
                } else {
                    setIdAlpha(m_LevelId[i][LINE_MOVE], 48);
                    getLevelWork(i, LINE_MOVE)->m_ScaleX = 0.72f;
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
        getLevelWorkAt(this, m_LevelOld * 3 + LINE_MOVE)->m_ScaleX += 0.15f;
        if (getLevelWorkAt(this, m_LevelOld * 3 + LINE_MOVE)->m_ScaleX > 1.2f) {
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
        getLevelWorkAt(this, m_Level * 3 + LINE_MOVE)->m_ScaleX -= 0.15f;
        if (getLevelWorkAt(this, m_Level * 3 + LINE_MOVE)->m_ScaleX < 1.0f) {
            setDispLevel(m_Level, LINE_NORMAL, true);
            getLevelWorkAt(this, m_Level * 3 + LINE_LIGHT)->setHideFamily(!true);
            getLevelWorkAt(this, m_Level * 3 + LINE_MOVE)->setHideFamily(!false);
            for (i = 0; i < LEVEL_NUM; i++) {
                getWork(m_LevelId[i][LINE_MOVE])->m_ScaleX = 1.0f;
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
