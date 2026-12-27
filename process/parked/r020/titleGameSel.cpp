/* r020 0x1418 cR020::titleGameSel, 99.87%, 786 of 786 instructions.
   What decided it: setDispId, setIdScale, setIdAlpha as inline functions of the class; both arms of the first `if` do the same (the game loads m_Mode for nothing).
   Open: one `ori $s5,0xFFFF` (the mask of showFamily in the loop behind `m_ModeOld != m_Mode`) stands one instruction too late, behind `li $s3,0x33`.
   No change: i * 3 + ID, an inline function for the number, the compare the other way round. permute.py, 3 minutes: nothing better. */
void cR020::titleGameSel() {
    int i;

    switch (m_Rno2) {
    case 0:
        SetPos_ModeID(m_Mode);
        m_Id.setDispFamily(ID_MODE, true);
        for (i = 0; i < GAME_NUM; i++) {
            if (i == m_Mode) {
                m_ModeAng[i] = 0.0f;
            } else {
                m_ModeAng[i] = 0.0f;
            }
            setDispId(ID_MODE_NORMAL + i * 3, false);
            setDispId(ID_MODE_LIGHT + i * 3, true);
            setDispId(ID_MODE_MOVE + i * 3, false);
        }
        m_Timer = 0;
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case 1:
        m_ModeOld = m_Mode;
        for (i = 0; i < GAME_NUM; i++) {
            if (m_Mode == i) {
                m_ModeAng[i] += 3.0f;
                if (m_ModeAng[i] > 160.0f) {
                    m_ModeAng[i] = 15.0f;
                }
            } else {
                m_ModeAng[i] += 1.0f;
                if (m_ModeAng[i] > 15.0f) {
                    m_ModeAng[i] = 15.0f;
                }
            }
        }
        if (Sys.m_Key.m_Onon & KEY_CURSOR_LEFT) {
            m_Mode--;
            if (m_Mode < 0) {
                m_Mode = GAME_NUM - 1;
            }
            Snd.SeCall(SE_BLK_0, 0x161, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Onon & KEY_CURSOR_RIGHT) {
            m_Mode++;
            if (m_Mode >= GAME_NUM) {
                m_Mode = 0;
            }
            Snd.SeCall(SE_BLK_0, 0x161, -1, -1, 0, 0);
        } else {
            if (++m_Timer > 3 && (Sys.m_Key.m_Push & KEY_TITLE_DECIDE)) {
                if (m_Mode == GAME_NEW) {
                    setRno(m_Rno0, m_Rno1, 10, 0);
                } else if (m_Mode == GAME_LOAD) {
                    setRno(m_Rno0, m_Rno1, 20, 0);
                } else {
                    setRno(m_Rno0, m_Rno1, 30, 0);
                }
                Snd.SeCall(SE_BLK_0, 0x160, -1, -1, 0, 0);
                break;
            }
            if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
                m_Id.setDispFamily(ID_MODE, false);
                setRno(m_Rno0, TITLE_PRESS_WAIT, 0, 0);
                Snd.SeCall(SE_BLK_0, 0x15E, -1, -1, 0, 0);
                break;
            }
        }
        if (m_ModeOld != m_Mode) {
            for (i = 0; i < GAME_NUM; i++) {
                setDispId(ID_MODE_NORMAL + i * 3, false);
                setDispId(ID_MODE_LIGHT + i * 3, false);
                setDispId(ID_MODE_MOVE + i * 3, true);
                if (i == m_ModeOld) {
                    setIdAlpha(ID_MODE_MOVE + i * 3, 80);
                    setIdScale(ID_MODE_MOVE + i * 3, 1.0f);
                } else {
                    setIdAlpha(ID_MODE_MOVE + i * 3, 48);
                    setIdScale(ID_MODE_MOVE + i * 3, 0.72f);
                }
            }
            if (m_Id.getIDWork(ID_MODE_LIGHT + m_Mode * 3)->m_X < m_Id.getIDWork(ID_MODE_LIGHT + m_ModeOld * 3)->m_X) {
                m_MoveX = 40.0f;
            } else {
                m_MoveX = -40.0f;
            }
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case 2:
        for (i = 0; i < GAME_NUM; i++) {
            if (i != m_ModeOld) {
                m_Id.getIDWork(ID_MODE_MOVE + i * 3)->m_X += m_MoveX;
            }
        }
        m_Id.getIDWork(ID_MODE_MOVE + m_ModeOld * 3)->m_ScaleX += 0.15f;
        if (m_Id.getIDWork(ID_MODE_MOVE + m_ModeOld * 3)->m_ScaleX > 1.2f) {
            SetPos_ModeID(m_Mode);
            for (i = 0; i < GAME_NUM; i++) {
                if (i == m_Mode) {
                    setDispId(ID_MODE_LIGHT + i * 3, false);
                    setDispId(ID_MODE_MOVE + i * 3, true);
                    setIdScale(ID_MODE_MOVE + i * 3, 1.2f);
                } else {
                    setDispId(ID_MODE_LIGHT + i * 3, true);
                    setDispId(ID_MODE_MOVE + i * 3, false);
                }
            }
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        break;
    case 3:
        m_Id.getIDWork(ID_MODE_MOVE + m_Mode * 3)->m_ScaleX -= 0.15f;
        if (m_Id.getIDWork(ID_MODE_MOVE + m_Mode * 3)->m_ScaleX < 1.0f) {
            setDispId(ID_MODE_LIGHT + m_Mode * 3, true);
            setDispId(ID_MODE_MOVE + m_Mode * 3, false);
            for (i = 0; i < GAME_NUM; i++) {
                setIdScale(ID_MODE_MOVE + i * 3, 1.0f);
            }
            setRno(m_Rno0, m_Rno1, 1, 0);
        }
        break;
    case 10: {
        int num = 0;
        for (i = 0; i < GAME_NUM; i++) {
            if (m_ModeAng[i] > 90.0f) {
                m_ModeAng[i] += 6.0f;
                if (m_ModeAng[i] >= 180.0f) {
                    m_ModeAng[i] = 180.0f;
                    num++;
                }
            } else {
                m_ModeAng[i] -= 6.0f;
                if (m_ModeAng[i] <= 0.0f) {
                    m_ModeAng[i] = 0.0f;
                    num++;
                }
            }
        }
        if (num >= GAME_NUM) {
            setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
        }
        m_Timer = 0;
        break;
    }
    case 11:
        if (++m_Timer > 2) {
            m_Id.setDispFamily(ID_MODE, false);
            for (i = 0; i < GAME_NUM; i++) {
                setDispId(ID_MODE_NORMAL + i * 3, false);
                setDispId(ID_MODE_LIGHT + i * 3, false);
                setDispId(ID_MODE_MOVE + i * 3, false);
            }
            setRno(m_Rno0, TITLE_LEVEL_SEL, 0, 0);
        }
        break;
    case 20:
        Snd.SeCall(SE_BLK_2, 15, -1, -1, 0, 0);
        Fade.start(0, 10, 0, 0, 0xFF000000, 30);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case 21:
        if (Fade.m_Status != 0 && !Fade.isEnd()) {
            break;
        }
        m_Id.setDispFamily(ID_TITLE, false);
        m_Id.setDispFamily(ID_MODE, false);
        m_Id.setDispFamily(ID_MODE, false);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case 22:
        SaveLoad->openLoad();
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case 23:
        if (bitCk(Sys.m_Flag5e4, cSys::FLAG5E4_SAVE_LOAD)) {
            break;
        }
        if (flagTest(&Sys.m_Flag584, 6)) {
            setRno(MODE_END, 0, 0, 0);
            Sys.m_Pad[0].m_StickToCross = 0;
            break;
        }
        m_Id.setDispFamily(ID_TITLE, true);
        m_Id.setDispFamily(ID_MODE, true);
        m_Id.setDispFamily(ID_MODE, true);
        setDispId(ID_E3, false);
        for (i = 0; i < GAME_NUM; i++) {
            setDispId(ID_MODE_NORMAL + i * 3, false);
            setDispId(ID_MODE_MOVE + i * 3, false);
        }
        Fade.start(0, 10, 0, 0xFF000000, 0, 20);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case 24:
        if (Fade.m_Status == 0 || Fade.isEnd()) {
            setRno(m_Rno0, m_Rno1, 1, 0);
        }
        break;
    case 30:
        Fade.start(0, 10, 0, 0, 0xFF000000, 15);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case 31:
        if (Fade.m_Status != 0 && !Fade.isEnd()) {
            break;
        }
        Sys.m_Pad[0].m_StickToCross = 0;
        getSubScr()->SubScrOn(SUB_SCR_OPTION_T, 0, 0);
        setRno(m_Rno0, m_Rno1, m_Rno2 + 1, 0);
    case 32:
        if (!bitCk(Sys.m_Flag5e4, 27) && (Fade.m_Status == 0 || Fade.isEnd())) {
            Sys.m_Pad[0].m_StickToCross = 1;
            setRno(m_Rno0, m_Rno1, 1, 0);
        }
        break;
    }
}
