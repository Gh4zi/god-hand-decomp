/* 96.9%. Only the load of m_U1 ($f19) comes later in the original, behind all other arguments.
   Excluded: the texture as a local with if / else or ?:. Next: the order or type of the parameters of drawTexRot (0x2c5ea8). */
static inline u32 *getTex(cIDWork *pWork) {
    if (pWork->m_pTex) {
        return pWork->m_pTex;
    }
    return IDSys->pManager->getTexAddr((eIdData)pWork->m_TexData, pWork->m_TexNo + 1);
}

void cIDBase::transSprite(cScrSpriteDraw *pDraw, cIDWork *pWork) {
    u32 *pTex = getTex(pWork);
    if (m_OtType == ID_OT_TYPE_DEFAULT) {
        pDraw->m_OtType = pWork->m_OtType;
    } else {
        pDraw->m_OtType = m_OtType;
    }
    pDraw->m_OtNo = pWork->m_OtNo;
    pDraw->drawTexRot(pTex, pWork->m_DispColor.rgba, (eSpriteRot)pWork->m_Align, pWork->m_DispX, pWork->m_DispY, pWork->getDispSize().x,
                      pWork->getDispSize().y, pWork->m_DispRot, pWork->m_U0, pWork->m_V0, pWork->m_U1, pWork->m_V1, pWork->field_0x80);
}
