/* main:0x129eb0. 64%: the game keeps the addresses of all three vectors, one in the frame (0x80($sp)): one address more that lives over the loop; speed is set by single members. Next: speed and pos declared inside of the loop body. */
void pl00::kickBomb() {
    cVec pos;
    cVec speed;
    cObjBase **pEnd = objbaseArray.m_pList->m_pEnd;
    for (cObjBase **p = objbaseArray.m_pList->m_pBegin; p != pEnd;) {
        cObjBase **pNow = p++;
        cOm60 *pBomb = (cOm60 *)*pNow;
        if (pBomb->m_ModelFlag & MODEL_SUSPEND) continue;
        if (pBomb->m_ModelFlag & MODEL_RELEASED) continue;
        if (!isIdInRange(pBomb->m_Id, OBJ_ID_OM, OBJ_ID_EF)) continue;
        if (!pBomb->isId(OBJ_ID_OM64)) continue;
        if (pBomb->ckParent()) continue;
        cMatrix inv;
        MtxInverse(inv, m_Mtx);
        pos = inv * *pBomb->m_pPos;
        if (pos.x < -0.8f) continue;
        if (pos.x > 0.8f) continue;
        if (pos.z < -0.8f) continue;
        if (pos.z > 2.5f) continue;
        if (pos.y < -0.7f) continue;
        if (pos.y > 2.0f) continue;
        speed.set(0.0f, 0.3f, 0.3f);
        capVu0ApplyMatrixXYZ(speed, m_Mtx, speed);
        pBomb->setThrow(speed, 0.0f);
        Snd.SeCall(SE_BLK_0, 0x119, *this, 0, 0, 0, 0);
    }
}
