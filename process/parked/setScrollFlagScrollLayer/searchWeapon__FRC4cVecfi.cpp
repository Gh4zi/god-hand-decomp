/* 77.9%. Stuck: 0x379 (OBJ_ID_OM79) is compared through a register taken out of the loop, the pointer of the loop is copied ($v0 = $s2), the object has $a0 first and $s0 only behind the test of the number. */
cOmWeapon *searchWeapon(const cVec &pos, f32 range, int all) {
    cObjBase **pEnd = objbaseArray.end();
    for (cObjBase **p = objbaseArray.begin(); p != pEnd;) {
        cObjBase *pObj = *p;
        p++;
        if (pObj->m_ModelFlag & cObj::MODEL_SUSPEND) {
            continue;
        }
        if (pObj->m_ModelFlag & cObj::MODEL_RELEASED) {
            continue;
        }
        if (!isIdIn(pObj->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            continue;
        }
        cOmWeapon *pWeapon = (cOmWeapon *)pObj;
        switch (pObj->m_Id) {
        case OBJ_ID_OM61:
        case OBJ_ID_OM62:
        case OBJ_ID_OM63:
        case OBJ_ID_OM68:
        case OBJ_ID_OM79:
        case OBJ_ID_OM80:
        case OBJ_ID_OMAF:
        case OBJ_ID_OMB7:
            break;
        default:
            continue;
        }
        if (!pWeapon->ckGetEnable()) {
            continue;
        }
        if (!all && pWeapon->isReserved()) {
            continue;
        }
        if (capVu0MagnitudeSqXZ(pos, *pWeapon->m_pPos) > range * range) {
            continue;
        }
        f32 height = pos.y - pWeapon->m_pPos->y;
        if (height > 1.7f) {
            continue;
        }
        if (height < -0.5f) {
            continue;
        }
        cVec from;
        cVec to;
        from = pos;
        to = *pWeapon->m_pPos;
        from.y += 0.5f;
        to.y += 0.5f;
        if (ChkLine(from, to, NULL, NULL, 7, 0, NULL, 0, NULL, NULL, 0, NULL, true)) {
            continue;
        }
        return pWeapon;
    }
    return NULL;
}
