/* main:0x12a108. 78%: the constants -0.5f and 0.5f of pos.y are not moved out of the loop, the game has all six outside; clearFire, the same loop with five constants, matches.
   loops.py: 55 instructions in the second pass, so only four of six go out; the game needs 49 or fewer there, or constants that live over 2 instructions (then the first pass takes them).
   Excluded: break, return behind all tests, the loop inside of the if, `||`, `&&`, >= and <=, the number first, inline isOut by value and by reference, limits or coordinates in locals, permute.py (4 minutes). */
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
