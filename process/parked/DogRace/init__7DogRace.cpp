/* 84%: the frame needs 0x10 bytes more and `this` belongs in $s5. The parts stand (the sort and the odds share the stack with `path`); next: the odds of the five as an inline function, `m_Dog` in the calls of setName and setOdds as pointers ($s1 to $s5 are &m_Dog[0] to &m_Dog[4]). */
void DogRace::init() {
    displayScrollLayer(1, true);
    m_Flag = 0;
    setStep(STEP_BET);
    m_Select = 0;
    m_Bet = 0;
    if (CoreSave.getClearNum() != 0 || CoreSave.ckClearStage(5)) {
        m_BetMax = BET_MAX_CLEAR;
    } else {
        m_BetMax = BET_MAX;
    }
    for (int i = 0; i < DOG_NUM; i++) {
        m_pGoal[i] = NULL;
    }
    for (int i = 0; i < DOG_NUM; i++) {
        DOG_PARAM param = DogParam[i][irand() % DOG_KIND_NUM];
        if (param.m_Wait >= 16 || frand(0.0f, 100.0f) <= param.m_Wait * 2) {
            param.m_Wait = 30;
        }
        m_Dog[i].initialize(i, param);
    }
    {
        DogRaceDog *pDog[DOG_NUM];
        for (int i = 0; i < DOG_NUM; i++) {
            pDog[i] = &m_Dog[i];
        }
        for (int i = 0; i < DOG_NUM - 1; i++) {
            for (int j = i + 1; j < DOG_NUM; j++) {
                if (pDog[i]->m_Ability < pDog[j]->m_Ability) {
                    DogRaceDog *pTemp = pDog[i];
                    pDog[i] = pDog[j];
                    pDog[j] = pTemp;
                }
            }
        }
        int oddsRange[DOG_NUM][2] = {{20, 50}, {30, 80}, {50, 100}, {80, 150}, {100, 200}};
        int odds;
        odds = irand() % (oddsRange[0][1] - oddsRange[0][0]) + oddsRange[0][0];
        pDog[0]->m_Odds = odds;
        if (odds >= oddsRange[1][0]) {
            odds = odds + irand() % (oddsRange[1][1] - odds);
        } else {
            odds = irand() % (oddsRange[1][1] - oddsRange[1][0]) + oddsRange[1][0];
        }
        pDog[1]->m_Odds = odds;
        if (odds >= oddsRange[2][0]) {
            odds = odds + irand() % (oddsRange[2][1] - odds);
        } else {
            odds = irand() % (oddsRange[2][1] - oddsRange[2][0]) + oddsRange[2][0];
        }
        pDog[2]->m_Odds = odds;
        if (odds >= oddsRange[3][0]) {
            odds = odds + irand() % (oddsRange[3][1] - odds);
        } else {
            odds = irand() % (oddsRange[3][1] - oddsRange[3][0]) + oddsRange[3][0];
        }
        pDog[3]->m_Odds = odds;
        if (odds >= oddsRange[4][0]) {
            odds = odds + irand() % (oddsRange[4][1] - odds);
        } else {
            odds = irand() % (oddsRange[4][1] - oddsRange[4][0]) + oddsRange[4][0];
        }
        pDog[4]->m_Odds = odds;
    }
    closeDoor(0, false);
    closeDoor(1, false);
    closeDoor(2, false);
    closeDoor(3, false);
    closeDoor(4, false);
    m_pData = NULL;
    char path[64];
    IDManager->getLocalFileName(path, "iddograce", -1);
    eDvdId id = Dvd.ReadAlloc(path, (void **)&m_pData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
    if (id == 0) {
        return;
    }
    Dvd.CheckWait(id);
    IDSys->pManager->setIDData((eIdData)ID_DATA_DOG_RACE, m_pData);
    m_BetId.initialize();
    m_StartId.initialize();
    m_ResultId.initialize();
    setCamera(BetCamPos, BetCamTarget);
    m_BetId.setBetMax(m_BetMax);
    m_BetId.setBet(0);
    m_BetId.setGold(CoreSave.getGold());
    m_BetId.setPage(DogRaceBetId::PAGE_SELECT);
    m_BetId.setName(0, m_Dog[0].m_Param.m_Name);
    m_BetId.setName(1, m_Dog[1].m_Param.m_Name);
    m_BetId.setName(2, m_Dog[2].m_Param.m_Name);
    m_BetId.setName(3, m_Dog[3].m_Param.m_Name);
    m_BetId.setName(4, m_Dog[4].m_Param.m_Name);
    m_BetId.setOdds(0, m_Dog[0].m_Odds);
    m_BetId.setOdds(1, m_Dog[1].m_Odds);
    m_BetId.setOdds(2, m_Dog[2].m_Odds);
    m_BetId.setOdds(3, m_Dog[3].m_Odds);
    m_BetId.setOdds(4, m_Dog[4].m_Odds);
}
