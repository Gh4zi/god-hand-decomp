/* 98.9%, order at 3 places, all in front of the loop over the pieces. One cause with cOme9, cOmDoor and cOmScrfix::R0_break, in cScrPiece::move() (tools/loops.py):
   1. the pass "loop" must take `1` (of isActive() == 1) and the high part of g_EmManage out of the loop in its first run. A run takes one out when (64 - 3 * the ones before) * life >= instructions:
      cOme9 has 60, cOmDoor 63, cOmScrfix 64. So either their life is 2 or more, or move() has 2 (cOme9) to 6 (cOmScrfix) instructions less at that point.
   2. Proven for `1`: `int on = 1;` at the top of move() and `isActive() == on` gives cOmDoor 99.59% and cOmScrfix 99.44%, cOl1a still matches; then only `lui %hi(g_EmManage)` is late in all four.
   Not landed: nobody writes that `on`. Open: which text gives both of them a longer life (life counts instructions and block notes between the first and the last use; two equal loads add up).
   Excluded for g_EmManage: a pointer or reference to it at the top or inside, inline functions by pointer, reference or without a parameter, `rate` in two statements.
   Excluded for `1`: 1 == isActive(), a local for the result, an early return, isActive() as bool, int, s8, u16, s16, u32, == true, a template or function that compares (80 to 90%).
   A vector product in a single instruction block instead of two gives cOme9 and cOmb3 a match, but changes cOl1a and leaves cOmScrfix.
   Excluded before: the test in the body with break, i outside of the for, a pointer to the piece, a block around BREAK_INIT.
   Counted again (threshold 64 in the first run, 3 less for each one taken out; the 96 of the index goes first, so g_EmManage needs a loop of at most 58): cOl1a 61 (matches, it must stay above 58),
   cOme9 and cOmb3 60, cOmDoor 63, cOmScrfix 64. So move() with exactly 2 instructions less decides cOme9 and cOmb3 and leaves cOl1a; cOmDoor and cOmScrfix need 3 and 4 more, or no 96 in front.
   A running pointer takes `1` and g_EmManage out in the first run, but the addresses of the piece are other ones (cOme9 51 to 55%, cOmDoor 84%); (m_Piece + i)->, a pointer to the array and u32 i: excluded.
*/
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
