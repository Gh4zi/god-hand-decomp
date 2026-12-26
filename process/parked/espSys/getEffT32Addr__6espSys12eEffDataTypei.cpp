/* 93.9% with a table whose places begin behind the number, get(no); two registers */
int espSys::getEffT32Addr(eEffDataType type, int no) {
    if (type == eEffDataType_IdCommon) {
        return (int)IDManager->getTexAddr(ID_DATA_COMMON, no);
    }
    EFF_DATA_SLOT *pSlot = getSlot(type);
    if (pSlot == 0) {
        return 0;
    }
    EFF_TABLE *pTable = pSlot->m_Data.m_pTex;
    if (pTable == 0) {
        return 0;
    }
    if (no >= pTable->m_Num) {
        return 0;
    }
    return pTable->m_Offset[no + 1] ? pTable->m_Offset[no + 1] + (int)pTable : 0;
}
