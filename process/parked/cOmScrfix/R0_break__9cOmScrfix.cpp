/* 96.11%: the game takes -1000.0f of cScrPiece::move() out of the loop, ours loads it in the loop (tools/loops.py: 64 instructions in the loop,
   1 to 3 too many for it). With `f32 limit = -1000.0f;` in move() (anywhere in it) this is 98.33% and cOm04::R0_break still matches;
   then only the order in front of the loop is left: the game has 1, -1000, g_EmManage, sp+0x10, 0, ours sp+0x10, 0, 1. The same order
   is the miss of cOmb3::R0_break, so one text of move() should give both.
   Excluded: the body with break, while, a pointer to the piece, &m_Rot.x for Adjust_theta_vec, an early return in move().
   Next: move() with `limit` on cOmb3 and cOme9; what else in move() is made before the loop. */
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
