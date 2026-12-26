/* 45 to 55.77% (with `if (m_Angle < ang) return 0` first), 52 instructions, 49 in the game. Stuck: the address of mtx (sp+0x10) is kept in a saved register, the game makes it anew for each call,
   as after a branch or for `target *= mtx` in cMotCamera::moveMotion. Excluded: conversions, .v, plain arrays, inline functions for each call. All else is equal. The same cause in cCamera::updateView and update.
   Next: what keeps cse from joining `sp + 0x10` over the calls (tools/gcse.py) */
f32 cAreaCamManager::calcLookAtRate(cVec dir, cVec rot) {
    AREA_CAM *area = m_pHit;
    cVec front;
    front.set(V0001[0], V0001[1], 1.0f);
    cMatrix mtx;
    sceVu0UnitMatrix(mtx);
    sceVu0RotMatrix(mtx, mtx, rot);
    sceVu0ApplyMatrix(front, mtx, front);
    f32 ang = capVu0Acos(sceVu0InnerProduct(dir, front));
    if (ang <= area->m_Angle) {
        return (area->m_Angle - ang) / area->m_Angle;
    }
    return 0.0f;
}
