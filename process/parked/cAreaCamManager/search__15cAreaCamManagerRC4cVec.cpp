/* 57.14% with the test of the area in an inline function that returns u8 (`return HitCheck(...)` twice): then all instructions are equal, only registers differ: hit gets $s2, needs $s1; this $s1 -> $s2;
   priority $s6 -> $s3; pos $s3 -> $s4. Excluded: order of the declarations, form of the loop, types bool / u8 / int. Next: more uses of hit and priority (two loops, or a second inline function) */
int cAreaCamManager::search(const cVec &pos) {
    if (!m_pArea) {
        return 0;
    }
    AREA_CAM *hit = 0;
    u8 priority = 0xFF;
    for (u32 i = 0; i < m_Head.m_Num; i++) {
        AREA_CAM *area = &m_pArea[i];
        bool in;
        if (area == m_pHit) {
            in = area->m_Area.HitCheck(pos, area->m_LeaveScale);
        } else {
            in = area->m_Area.HitCheck(pos);
        }
        if (in && area->m_Priority < priority) {
            hit = area;
            priority = area->m_Priority;
        }
    }
    if (hit) {
        m_pHit = hit;
        return 1;
    }
    m_pHit = 0;
    return 0;
}
