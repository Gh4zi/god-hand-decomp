/* 55%, one nop more: m_Num gets $a1 in ours, $v0 in the game, and the line of the list $v1. Excluded: the good case first (47%). Next: m_Num or the list in another local, an index in place of the pointer. */
BGM_ROOM_ATTR *cSnd::GetBgmRoomAttr(int no, int *pNum) {
    if (!m_pBgmTbl) {
        return 0;
    }
    BGM_ROOM_ATTR_LIST *list = &m_pBgmTbl->m_pList[no];
    if (list->m_Num == 0) {
        return 0;
    }
    *pNum = list->m_Num;
    return &m_pBgmTbl->m_pRoomAttr[list->m_Top];
}
