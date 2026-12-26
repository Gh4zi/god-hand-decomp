/* main:0x129cc8. 78%: the address of inv gets a register over the loop, the game makes it anew ($sp + 0x10). Excluded: order of declarations, while, break. */
int pl00::checkKickBomb() {
    cVec pos;
    cMatrix inv;
    if (m_pThrowObj) {
        return 0;
    }
    MtxInverse(inv, m_Mtx);
    cObjBase **pEnd = objbaseArray.m_pList->m_pEnd;
    for (cObjBase **p = objbaseArray.m_pList->m_pBegin; p != pEnd;) {
        cObjBase **pNow = p++;
        cOm60 *pBomb = (cOm60 *)*pNow;
        if (pBomb->m_ModelFlag & MODEL_SUSPEND) continue;
        if (pBomb->m_ModelFlag & MODEL_RELEASED) continue;
        if (!isIdInRange(pBomb->m_Id, OBJ_ID_OM, OBJ_ID_EF)) continue;
        if (!pBomb->isId(OBJ_ID_OM64)) continue;
        if (pBomb->ckParent()) continue;
        pos = inv * *pBomb->m_pPos;
        if (pos.x < -0.5f) continue;
        if (pos.x > 0.5f) continue;
        if (pos.z < -0.5f) continue;
        if (pos.z > 2.0f) continue;
        if (pos.y < -0.5f) continue;
        if (pos.y > 1.5f) continue;
        SetActionKickBomb();
        return 1;
    }
    return 0;
}
