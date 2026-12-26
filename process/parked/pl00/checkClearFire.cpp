/* main:0x12a108. 78%: the constants -0.5f and 0.5f of pos.y are not moved out of the loop, the game has all six outside; clearFire, the same loop, matches. Excluded: break, the loop inside of the if, one test for y. */
void pl00::checkClearFire() {
    if (m_pThrowObj) {
        return;
    }
    for (u32 i = 0; i < 2; i++) {
        cOmbb *pFire = (cOmbb *)g_EmManage.GetOmbb(i);
        if (!pFire) continue;
        if (!pFire->isFire()) continue;
        cVec pos;
        cMatrix inv;
        MtxInverse(inv, m_Mtx);
        pos = inv * pFire->getPartsPos();
        if (pos.x < -1.0f) continue;
        if (pos.x > 1.0f) continue;
        if (pos.z < -0.8f) continue;
        if (pos.z > 3.0f) continue;
        if (pos.y < -0.5f) continue;
        if (pos.y > 0.5f) continue;
        SetActionClearFire();
        return;
    }
}
