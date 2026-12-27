/* getAreaRate__11cWorldLighti
   64.7%. The rate is held in an integer register (mfc1, lw, mtc1) until the one return; here in $f0. Search as an inline function with one or two returns: 32%. Next: a type for the rate that is a class or union */
f32 cWorldLight::getAreaRate(int no) {
    if (m_pObjArea == 0 || no == 0) {
        return 1.0f;
    }
    f32 rate = 1.0f;
    for (u32 i = 0; i < m_pObjArea->m_Num; i++) {
        if (m_pObjArea->m_Area[i].m_No == no) {
            rate = m_pObjArea->m_Area[i].m_Rate;
            break;
        }
    }
    return rate;
}
