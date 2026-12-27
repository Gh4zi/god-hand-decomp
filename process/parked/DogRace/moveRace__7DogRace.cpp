/* 99.8%: one `ori $s4, 0xFFFD` (the mask ~2 of setDisp in the loop of RACE_INIT) three instructions too late.
 * Cause (dump of `loop`): the mask lives for one instruction only, so the first pass over the loop leaves it (64 instructions) and the second one takes it
 * out, behind the counted addresses; the game has it in front of them. `u32 mask = ~2; m_ModelFlag &= mask;` in setDisp gives a MATCH here, but moveBet
 * (76 instructions in its loop) then takes it out too early. So this loop has some instructions less in front of `loop` (about 57 instead of 64), or
 * setDisp another form that fits both. Excluded: PI or 1.0f in a local, a pointer to the dog, setSpeed(), getters, the order of the statements, all forms of
 * setDisp with bitOff / `? :` / a local flag. permute.py was started for 8 minutes and had found nothing when last looked at; its end was not seen. */
void DogRace::moveRace() {
    switch (m_SubStep) {
    case RACE_INIT:
        bitOffTop(&Sys.m_StopFlag2, 5);
        bitOffTop(&Sys.m_StopFlag2, 2);
        bitOffTop(&Sys.m_StopFlag2, 3);
        bitOffTop(&Sys.m_StopFlag2, 4);
        for (int i = 0; i < DOG_NUM; i++) {
            if (m_pStart[i]) {
                m_Dog[i].setPos(*m_pStart[i]->m_pPos);
            }
            m_Dog[i].setRot(cVec(0.0f, PI, 0.0f));
            m_Dog[i].setDisp(true);
            bitOff(m_Dog[i].m_pObj->m_Stat, cOm71::STAT_NO_SPEED);
            SetMotionStep(m_Dog[i].m_pObj, 1.0f);
        }
        setCamera(RaceCamPos, RaceCamTarget);
        m_Se[SE_NOISE] = Snd.SeCall(SE_BLK_2, 1, m_pCamera->m_Pos.v, 0, 0);
        Fade.start(0, 10, 0, 0xFF000000, 0, 15);
        m_SubStep++;
        break;
    case RACE_FADE:
        if (Fade.isEnd()) {
            Snd.BgmEventStart((eBgmReqNo)35, 0, 0);
            m_StartId.startCount();
            m_SubStep++;
        }
        break;
    case RACE_COUNT:
        if (m_StartId.isCountEnd()) {
            openDoor(0, true);
            openDoor(1, true);
            openDoor(2, true);
            openDoor(3, true);
            openDoor(4, true);
            m_Se[SE_START] = Snd.SeCall(SE_BLK_2, 2, m_pCamera->m_Pos.v, 0, 0);
            m_SubStep++;
        }
        break;
    case RACE_RUN: {
        moveFall();
        moveSpurt();
        moveStart();
        moveCamera();
        checkSpurtSe();
        cVec pos;
        for (int i = 0; i < DOG_NUM; i++) {
            m_Dog[i].getPos(pos);
            if (pos.z <= GoalZ) {
                m_StartId.setGoal(DogRaceStartId::GOAL_IN);
                m_Timer = 30;
                m_SubStep++;
                break;
            }
        }
        break;
    }
    case RACE_FIRST:
        if (countDown()) {
            m_Timer = 60;
            m_SubStep++;
        }
        break;
    case RACE_LAST:
        if (countDown()) {
            cVec pos;
            int isAll = 1;
            for (int i = 0; i < DOG_NUM; i++) {
                m_Dog[i].getPos(pos);
                if (pos.z > GoalZ) {
                    isAll = 0;
                }
            }
            if (isAll) {
                Fade.start(0, 10, 0, 0, 0xFF000000, 15);
                Snd.SeStop((eSndId)m_Se[SE_NOISE]);
                Snd.SeStop((eSndId)m_Se[SE_START]);
                Snd.SeStop((eSndId)m_Se[SE_SPURT]);
                m_SubStep++;
            }
        }
        break;
    case RACE_END:
        if (Fade.isEnd()) {
            setStep(STEP_RESULT);
        }
        break;
    }
    cVec pos;
    switch (m_Select) {
    case 0:
        m_Dog[0].getPos(pos);
        pos.y += 0.6f;
        pos.z += 0.2f;
        break;
    case 1:
        m_Dog[1].getPos(pos);
        pos.y += 0.5f;
        pos.z += 0.2f;
        break;
    case 2:
        m_Dog[2].getPos(pos);
        pos.y += 0.4f;
        pos.z += 0.2f;
        break;
    case 3:
        m_Dog[3].getPos(pos);
        pos.y += 0.4f;
        pos.z += 0.2f;
        break;
    case 4:
        m_Dog[4].getPos(pos);
        pos.y += 0.4f;
        pos.z += 0.2f;
        break;
    }
    if (pos.z > GoalZ - 10.0f) {
        m_StartId.setMark(pos, pos.z > GoalZ - 10.0f);
    }
    checkGoal();
    m_StartId.move();
    m_StartId.trans();
}
