/* 98.91%. The cause and what is excluded: process/parked/cOmb3/R0_break__5cOmb3.cpp. */
void cOme9::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT:
        Snd.SeCall(SE_BLK_2, 9, *this, 0, 0, 0, 0);
        setAllPiece();
        breakCommon();
        m_Timer = 30;
        SetEffect(eEffDataType_Ome9, eEffId_1, this, 0, -1, (cObj *)-1);
        m_Rno1 = BREAK_FLY;
        m_Rno2 = 0;
        m_Rno3 = 0;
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

    for (int i = 1; i < PIECE_NUM && m_PartsNum != i; i++) {
        m_Piece[i].move();
    }
}

