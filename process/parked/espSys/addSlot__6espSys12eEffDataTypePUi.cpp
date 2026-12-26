/* 52%: the block of add() stands behind the loop, the place in the table has two pointers; excluded: break, a pointer in the loop, an inline search */
int espSys::addSlot(eEffDataType type, u32 *pFile) {
    EFF_DATA_SLOT *pSlot = getSlot(type);
    if (pSlot) {
        pSlot->m_RefCnt++;
        return 1;
    }
    pSlot = getFreeSlot();
    if (pSlot == 0) {
        return 0;
    }
    pSlot->add(type, pFile);
    return 1;
}
