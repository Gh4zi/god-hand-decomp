/* 96.11%, 99.44% with an `on` as there. The cause and what is excluded: process/parked/cOmb3/R0_break__5cOmb3.cpp. */
void cOmScrfix::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT:
        setBreakEffect();
        callBreakSe();
        setAllPiece();
        breakCommon();
        if (m_pDamageGive) {
            m_pDamageGive->SetDamageCollFlashActive(true, 4);
        }
        m_BreakTimer = 30;
        m_Rno1 = BREAK_FLY;
        m_Rno2 = 0;
        m_Rno3 = 0;
    case BREAK_FLY:
        if (--m_BreakTimer <= 0) {
            m_BreakTimer = 15;
            m_Rno1 = BREAK_FADE;
            m_Rno2 = 0;
            m_Rno3 = 0;
        }
        break;
    case BREAK_FADE:
        m_BreakTimer--;
        m_Color.w = m_BreakTimer / 15.0f;
        if (m_BreakTimer <= 0) {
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

    for (int i = 0; i < m_PieceNum && i < m_PartsNum; i++) {
        m_pPiece[i].move();
    }
}
