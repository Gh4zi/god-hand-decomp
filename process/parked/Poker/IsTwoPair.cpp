/* 64.8% (88 instructions, the game 86): the compiler takes the test of the inner loop over j apart (a copy of it stands in front). In the game &m_pCard[i] ($t3) is made before that loop and m_pCard[i] is loaded again in each turn, and the loop begins with beql i, j.
   Excluded: m_pObj->m_NumberId written out (57%), `continue` in place of &&. Next: another form of the loop (while, do), the loop over j as an inline function that returns the single card. */
bool Poker::IsTwoPair() {
    u16 no[HAND_NUM];
    u16 num[HAND_NUM];
    GetNumberNum(&no[0], &num[0], &no[1], &num[1], &no[2], &num[2], &no[3], &num[3], &no[4], &num[4]);
    u16 count = 0;
    for (int i = 0; i < HAND_NUM; i++) {
        if (num[i] == 2) {
            count++;
        }
    }
    if (count == 2) {
        for (int i = 0; i < HAND_NUM; i++) {
            int single = (s8)i;
            for (int j = 0; j < HAND_NUM; j++) {
                if (i != j && m_pCard[i]->GetNumber() == m_pCard[j]->GetNumber()) {
                    single = -1;
                    break;
                }
            }
            if (single != -1) {
                for (int j = 0; j < HAND_NUM; j++) {
                    if (single == j) {
                        bitOff(m_pCard[j]->m_Flag, PokerCard::FLAG_HAND);
                    } else {
                        bitOn(m_pCard[j]->m_Flag, PokerCard::FLAG_HAND);
                    }
                }
            }
        }
        return true;
    }
    return false;
}
