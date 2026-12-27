/* 92% with m_Data first, 75% as here. The stores are m_No, m_OtType, m_Data in the original, but data has $s0 and no $s1, which only comes with m_Data first.
   Excluded: all orders of the three lines, each with data / m_Data and no / m_No in the call.
   Next: an inline function that sets some of them. */
int cIDBase::initialize(eIdData data, eIdNo no) {
    clear();
    m_No = no;
    m_Data = data;
    m_OtType = ID_OT_TYPE_DEFAULT;
    u32 *pData = IDSys->pManager->getGroupAddr(data, no + 1);
    if (pData == 0) {
        return 0;
    }
    if (setWorkFromData(pData)) {
        resetAnim();
    }
    return 1;
}
