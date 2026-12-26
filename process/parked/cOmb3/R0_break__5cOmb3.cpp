/* 98.9%, order at 3 places, all in front of the loop over the pieces: the game loads the address of g_EmManage first and
   sp+0x10 (the matrix of cScrPiece::move) last, ours the other way round. The same text matches in cOl1a.cpp and nine others,
   which have 9 or more pieces and SetEffectPos in BREAK_INIT.
   Excluded: the test in the body with break, i outside of the for, a pointer to the piece, a block around BREAK_INIT.
   Next: tools/loops.py on this and on cOl1a::R0_break; which text of move() gives the address of the manager before the matrix. */
void cOmb3::R0_break() {
    switch (m_Rno1) {
    case BREAK_INIT:
        if (m_pDamageTake) {
            m_pDamageTake->SetDamageCollActive(false);
        }
        if (m_pDamageGive[0]) {
            m_pDamageGive[0]->SetDamageCollActive(false);
        }
        if (m_pDamageGive[1]) {
            m_pDamageGive[1]->SetDamageCollActive(false);
        }
        Snd.SeStop((eSndId)m_SeId);
        m_SeId = 0;
        setAllPiece();
        breakCommon();
        m_Timer = 30;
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
