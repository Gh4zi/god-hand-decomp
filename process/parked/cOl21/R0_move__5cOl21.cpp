/* matches as it stands here as soon as include/vu0.h has "+m"(d) in place of "=m"(d) (process/leads/vu0_target.md; the main session decides). The old note: */
/* 98.29%, registers at 4 places, all in the last statement of the loop over the objects: *p gets $v0 and its m_pPos $v1, needs $v1 and $v0.
   Excluded: continue, switch (worse), a local for the object or for the place, a = a + b (worse).
   Next: isNear() or operator+= with another return type; tools/lreg.py. */
void cOl21::R0_move() {
    pl00 *pl = (pl00 *)Getplayer();
    f32 rate = g_EmManage.GetSpeedRate();
    cVec move(0.0f, 0.0f, 0.0f);
    switch (m_Rno1) {
    case R1_FLOAT:
        move = m_Speed * rate;
        *m_pPos += move;
        if (m_pPos->x <= m_From.x || m_pPos->x >= m_To.x) {
            m_Speed.x = -m_Speed.x;
            m_Speed.z = -m_Speed.z;
        }
        m_Timer -= rate;
        if (m_Timer <= 0.0f && fpuAbs(m_BasePos.x - (m_pPos->x + m_Speed.x)) <= fpuAbs(m_Speed.x)) {
            m_Rno1 = R1_STOP;
            m_Timer = 60.0f;
        }
        break;
    case R1_STOP:
        m_Timer -= rate;
        if (m_Timer <= 0.0f) {
            m_Rno1 = R1_FLOAT;
            m_Timer = 60.0f;
        }
        break;
    }

    if (pl->func_0012CEF0()) {
        m_IsPlLand = 0;
    } else {
        if (isNear(*pl->m_pPos, 3.8f)) {
            *pl->m_pPos += move;
            pl->m_PosOld = *pl->m_pPos;
            pl->func_0012CDF0(move);
        }
        if (!m_IsPlLand) {
            if (isNear(*pl->m_pPos, 5.3f)) {
                cVec pos(0.0f, 0.0f, 1.0f);
                sceVu0ApplyMatrix(pos, m_Mtx, pos);
                cVec way = *m_pPos - *pl->m_pPos;
                *pl->m_pPos += way * 0.5f;
                pl->m_PosOld = *pl->m_pPos;
            }
            m_IsPlLand = 1;
        }
    }

    for (cObjBase **p = objbaseArray.begin(); p != objbaseArray.end(); p++) {
        if ((*p)->m_Id != OBJ_ID_OL21 && (*p)->m_Id != OBJ_ID_PL00) {
            if (isNear(*(*p)->m_pPos, 3.8f)) {
                *(*p)->m_pPos += move;
            }
        }
    }
}
