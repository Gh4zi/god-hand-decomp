/* 66.7% (89 instructions, the game 93): the search of the pair. In the game the loop over j tests its end first, m_pCard[i] ($t0) is loaded once in front of it, and both numbers of pair[] are stored in the loop.
   Excluded: m_pObj->m_NumberId written out (62.6%), `continue` in place of the `if`. Next: a local PokerCard *pCard = m_pCard[i]; compare with IsFourCard, whose loops match. */
bool Poker::IsOnePair() {
    u16 no[HAND_NUM];
    u16 num[HAND_NUM];
    GetNumberNum(&no[0], &num[0], &no[1], &num[1], &no[2], &num[2], &no[3], &num[3], &no[4], &num[4]);
    u16 count = 0;
    for (int i = 0; i < HAND_NUM; i++) {
        if (num[i] == 2) {
            count++;
        }
    }
    if (count == 1) {
        u16 pair[2];
        for (int i = 0; i < HAND_NUM - 1; i++) {
            for (int j = i + 1; j < HAND_NUM; j++) {
                if (m_pCard[i]->GetNumber() == m_pCard[j]->GetNumber()) {
                    pair[0] = i;
                    pair[1] = j;
                    break;
                }
            }
        }
        for (int i = 0; i < HAND_NUM; i++) {
            bitOff(m_pCard[i]->m_Flag, PokerCard::FLAG_HAND);
        }
        bitOn(m_pCard[pair[0]]->m_Flag, PokerCard::FLAG_HAND);
        bitOn(m_pCard[pair[1]]->m_Flag, PokerCard::FLAG_HAND);
        return true;
    }
    return false;
}
