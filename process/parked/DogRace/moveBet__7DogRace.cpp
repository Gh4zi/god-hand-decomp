/* 85%: 7 instructions too many; one pointer into m_Dog too many in the loop of BET_INIT ($s7), the original has two from the same start (one only for the last statement, m_Stat). Next: the calls of SeCall and Fade.start at the end of the cases are shared in the original. */
void DogRace::moveBet() {
    switch (m_SubStep) {
    case BET_INIT:
        m_Select = 0;
        for (int i = 0; i < DOG_NUM; i++) {
            m_Dog[i].setPos(BetDogPos);
            m_Dog[i].setRot(BetDogRot);
            m_Dog[i].setMotionWait();
            if (i == m_Select) {
                m_Dog[i].setDisp(true);
            } else {
                m_Dog[i].setDisp(false);
                m_Dog[i].setStat2();
            }
            bitOn(m_Dog[i].m_pObj->m_Stat, cOm71::STAT_NO_SPEED);
        }
        Fade.start(0, 10, 0, 0xFF000000, 0, 15);
        m_SubStep++;
        break;
    case BET_FADE:
        if (Fade.isEnd()) {
            m_SubStep++;
        }
        break;
    case BET_SELECT:
        moveTestKey();
        if (Sys.m_Key.m_Onon & (KEY_LIST_UP | KEY_LIST_DOWN)) {
            if (Sys.m_Key.m_Onon & KEY_LIST_UP) {
                m_Select--;
                if (m_Select < 0) {
                    m_Select = DOG_NUM - 1;
                }
            } else if (Sys.m_Key.m_Onon & KEY_LIST_DOWN) {
                m_Select++;
                if (m_Select >= DOG_NUM) {
                    m_Select = 0;
                }
            }
            for (int i = 0; i < DOG_NUM; i++) {
                if (i == m_Select) {
                    m_Dog[i].setDisp(true);
                } else {
                    m_Dog[i].setDisp(false);
                }
            }
            m_BetId.setSelect(m_Select);
            Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            m_BetId.setPage(DogRaceBetId::PAGE_BET);
            Snd.SeCall(SE_BLK_0, SE_NO_DECIDE, -1, -1, 0, 0);
            m_SubStep += 2;
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            Fade.start(0, 10, 0, 0, 0xFF000000, 15);
            Snd.SeCall(SE_BLK_0, SE_NO_CANCEL, -1, -1, 0, 0);
            m_SubStep++;
        }
        break;
    case BET_CANCEL:
        if (Fade.isEnd()) {
            setStep(STEP_END);
        }
        break;
    case BET_GOLD:
        if (Sys.m_Key.m_Onon & KEY_LIST_UP) {
            if (m_Bet < m_BetMax && CoreSave.getGold() >= BET_UNIT) {
                CoreSave.subGold(BET_UNIT);
                m_Bet += BET_UNIT;
                m_BetId.setBet(m_Bet);
                m_BetId.setGold(CoreSave.getGold());
                Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
            }
        } else if (Sys.m_Key.m_Onon & KEY_LIST_DOWN) {
            if (m_Bet > 0) {
                CoreSave.addGold(BET_UNIT, false);
                m_Bet -= BET_UNIT;
                m_BetId.setBet(m_Bet);
                m_BetId.setGold(CoreSave.getGold());
                Snd.SeCall(SE_BLK_0, SE_NO_CURSOR, -1, -1, 0, 0);
            }
        } else if (Sys.m_Key.m_Push & KEY_MENU_DECIDE) {
            if (m_Bet > 0) {
                Snd.BattleBgmAllPause(20.0f);
                Snd.SeCall(SE_BLK_0, SE_NO_DECIDE, -1, -1, 0, 0);
                Fade.start(0, 10, 0, 0, 0xFF000000, 15);
                m_SubStep++;
            } else {
                Snd.SeCall(SE_BLK_0, SE_NO_CANCEL, -1, -1, 0, 0);
            }
        } else if (Sys.m_Key.m_Push & KEY_MENU_CANCEL) {
            CoreSave.addGold(m_Bet, false);
            m_Bet = 0;
            m_BetId.setBet(0);
            m_BetId.setGold(CoreSave.getGold());
            Snd.SeCall(SE_BLK_0, SE_NO_CANCEL, -1, -1, 0, 0);
            m_BetId.setPage(DogRaceBetId::PAGE_SELECT);
            m_SubStep -= 2;
        }
        break;
    case BET_END:
        if (Fade.isEnd()) {
            setStep(STEP_RACE);
        }
        break;
    }
    m_BetId.move();
    m_BetId.trans();
}
