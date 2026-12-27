/* 65%. Same instructions; the load of m_TexData (last argument) comes first of the whole numbers, in the original last, so the work has $t2 and not $t3.
   Excluded: the whole numbers in front of the floats in drawNumber (54%), the digits, the width or the whole size as a local.
   Next: the order of the parameters of drawNumber (0x2c70a8) once more; the same cause as in transSprite. */
void cIDBase::transNumber(cScrSpriteDraw *pDraw, cIDWork *pWork) {
    if (m_OtType == ID_OT_TYPE_DEFAULT) {
        pDraw->m_OtType = pWork->m_OtType;
    } else {
        pDraw->m_OtType = m_OtType;
    }
    pDraw->m_OtNo = pWork->m_OtNo;
    pDraw->drawNumber(pWork->m_Digit, pWork->m_Number, pWork->m_DispX, pWork->m_DispY, pWork->getDispSize().x / pWork->m_Digit,
                      pWork->getDispSize().y, pWork->m_U0, pWork->m_DispColor.rgba, isFlag(pWork->m_Flag, cIDWork::FLAG_NUMBER_ZERO),
                      pWork->m_Align, pWork->m_TexNo, pWork->m_TexData);
}
