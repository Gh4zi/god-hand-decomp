/* 97.12%, 99.59% with an `on` as there. The cause and what is excluded: process/parked/cOmb3/R0_break__5cOmb3.cpp. */
void cOmDoor::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT: {
        tagEFF_PARAM param;
        if (bitTest(m_OmFlag, 5)) {
            param.m_Flag = tagEFF_PARAM::FLAG_EVENT;
        }
        cVec pos; /* not used */
        pos = *getPos();
        SetEffect(eEffDataType_0, eEffId_26, this, &param, -1, (cObj *)-1);
        Snd.SeCall(SE_BLK_2, 0, *this, 0, 0, 0, 0);
        setAllPiece();
        breakCommon();
        if (m_pObjColl) {
            g_CollScr.release(m_pObjColl);
            m_pObjColl = 0;
        }
        m_Timer = 30;
        m_Rno1 = BREAK_FLY;
        m_Rno2 = 0;
        m_Rno3 = 0;
    }
    case BREAK_FLY:
        if (--m_Timer <= 0) {
            m_Timer = 15;
            m_Rno1 = BREAK_FADE;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_FADE:
        m_Timer--;
        m_Color.w = m_Timer / 15.0f;
        if (m_Timer <= 0) {
            m_Rno1 = BREAK_END;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_END:
        m_Rno0 = R0_DIE;
        m_Rno1 = 0;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }

    for (int i = 1; i < m_PieceNum && m_PartsNum != i; i++) {
        m_pPiece[i].move();
    }
}
