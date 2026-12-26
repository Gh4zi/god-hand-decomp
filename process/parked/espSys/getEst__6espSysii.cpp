/* 96.8%, one register differs in the sum of the place */
EST_FILE *espSys::getEst(int type, int no) {
    if (type == eEffDataType_Sst) {
        return getSst(no);
    }
    EFF_DATA_SLOT *pSlot = getSlot((eEffDataType)type);
    if (pSlot == 0) {
        return 0;
    }
    EFF_TABLE *pTable = pSlot->m_Data.m_pEst;
    if (pTable == 0 || no - 1 >= pTable->m_Num) {
        return 0;
    }
    return (EST_FILE *)pTable->get(no);
}
