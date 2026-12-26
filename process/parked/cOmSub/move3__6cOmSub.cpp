/* move3__6cOmSub, 83%, 596 of 595. Never repaired by itself: it needs addPos in its right form first (isGameObj, the reference to the place), see setStartPos. */

int cOmSub::move3() {
    m_Count += 1.0f;
    cVec move;
    f32 rate = g_EmManage.GetSpeedRate();
    switch (m_Step) {
    case STEP3_INIT:
        if (m_Reverse == 1) {
            m_AccelPos = m_AccelPos * -1.0f;
        }
        m_Count = 1.0f;
        m_Step++;
    case STEP3_FALL:
        move = m_AccelPos * rate;
        m_SpeedPos = m_SpeedPos + move;
        move = m_SpeedPos * rate;
        if (m_Flag & FLAG_GROUND) {
            if (m_AccelPos.y > 0.0f) {
                if (m_pPos->y + move.y < m_EndPos.y) {
                    addPos(move);
                    return 1;
                }
            } else {
                if (m_pPos->y + move.y > m_EndPos.y) {
                    addPos(move);
                    return 1;
                }
            }
            move = m_SpeedPos;
            move.y -= m_pPos->y + m_SpeedPos.y - m_EndPos.y;
            addPos(move);
            m_SpeedPos.y *= -m_BounceRate;
            if (fabsf(m_AccelPos.y) < fabsf(m_SpeedPos.y)) {
                return 1;
            }
        }
        m_Step++;
    case STEP3_FINISH:
        if (m_Flag & FLAG_GROUND) {
            move = *m_pPos - m_StartPos;
            move.y = m_EndPos.y - m_StartPos.y;
        }
        setStartPos();
        addPos(move);
        m_Step++;
    case STEP3_END:
        return 0;
    }
    return 1;
}
