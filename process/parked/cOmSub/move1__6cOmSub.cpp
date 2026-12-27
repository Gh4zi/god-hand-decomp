/* move1__6cOmSub, 98.07%, 2014 of 2016. One copy is missing: behind the call of getVibration the game has the address of vibAng ($s0) copied to $t2, and uses $t2 in the three vecAdd(ang, vibAng, ang); the rest are registers that follow from it. Tried: a reference or pointer to vibAng, an array, a struct, the other order of the two. */

int cOmSub::move1() {
    m_Count += g_EmManage.GetSpeedRate();
    cVec vibPos;
    cVec vibAng;
    getVibration(vibPos, vibAng);
    switch (m_Step) {
    case STEP_INIT: {
        f32 all = m_RateBegin + m_RateEnd;
        if (all > 1.0f) {
            m_RateBegin /= all;
            m_RateEnd /= all;
        }
        f32 sum = m_RateBegin + m_RateEnd;
        m_Time1 = m_Time0 * m_RateBegin;
        m_Time3 = m_Time0 * m_RateEnd;
        m_Time2 = m_Time0 - (m_Time1 + m_Time3);
        f32 rate = (1.0f - sum) / ((1.0f - sum) + sum * 0.5f);

        cVec evenPos;
        cVec allPos;
        vecSub(m_EndPos, m_StartPos, allPos);
        vecScale(allPos, rate, evenPos);
        cVec evenAng;
        cVec allAng;
        vecSub(m_EndAng, m_StartAng, allAng);
        vecScale(allAng, rate, evenAng);

        cVec restPos;
        cVec beginPos;
        cVec endPos;
        if (sum > 0.0f) {
            vecSub(allPos, evenPos, restPos);
            vecScale(restPos, m_RateBegin / sum, beginPos);
            vecSub(restPos, beginPos, endPos);
        } else {
            beginPos.set(0.0f, 0.0f, 0.0f);
            endPos.set(0.0f, 0.0f, 0.0f);
        }
        cVec restAng;
        cVec beginAng;
        cVec endAng;
        if (sum > 0.0f) {
            vecSub(allAng, evenAng, restAng);
            vecScale(restAng, m_RateBegin / sum, beginAng);
            vecSub(restAng, beginAng, endAng);
        } else {
            beginAng.set(0.0f, 0.0f, 0.0f);
            endAng.set(0.0f, 0.0f, 0.0f);
        }

        if (m_Time1 > 0.0f) {
            vecScale(beginPos, 2.0f / (m_Time1 * m_Time1), m_AccelPos);
            vecScale(beginAng, 2.0f / (m_Time1 * m_Time1), m_AccelAng);
        } else {
            m_AccelPos.set(0.0f, 0.0f, 0.0f);
            m_AccelAng.set(0.0f, 0.0f, 0.0f);
        }
        if (m_Time3 > 0.0f) {
            vecScale(endPos, -2.0f / (m_Time3 * m_Time3), m_BrakePos);
            vecScale(endAng, -2.0f / (m_Time3 * m_Time3), m_BrakeAng);
        } else {
            m_BrakePos.set(0.0f, 0.0f, 0.0f);
            m_BrakeAng.set(0.0f, 0.0f, 0.0f);
        }
        if (m_Time2 > 0.0f) {
            vecScale(evenPos, 1.0f / m_Time2, m_SpeedPos);
            vecScale(evenAng, 1.0f / m_Time2, m_SpeedAng);
        } else {
            vecScale(m_AccelPos, m_Time1, m_SpeedPos);
            vecScale(m_AccelAng, m_Time1, m_SpeedAng);
        }
        m_Count = 1.0f;
        m_Step++;
    }
    case STEP_BEGIN:
        if (m_Count <= m_Time1) {
            cVec pos;
            cVec ang;
            f32 way = m_Count * m_Count * 0.5f;
            vecScale(m_AccelPos, way, pos);
            vecScale(m_AccelAng, way, ang);
            vecAdd(pos, vibPos, pos);
            vecAdd(ang, vibAng, ang);
            setStartPos();
            addPos(pos);
            addAng(ang);
            break;
        }
        m_Step++;
    case STEP_EVEN_INIT:
        m_Step++;
    case STEP_EVEN:
        if (m_Count <= m_Time1 + m_Time2) {
            cVec pos;
            cVec ang;
            f32 way = m_Time1 * m_Time1 * 0.5f;
            vecScale(m_AccelPos, way, pos);
            vecScale(m_AccelAng, way, ang);
            cVec add;
            f32 time = m_Count - m_Time1;
            vecScale(m_SpeedPos, time, add);
            vecAdd(pos, add, pos);
            vecScale(m_SpeedAng, time, add);
            vecAdd(ang, add, ang);
            vecAdd(pos, vibPos, pos);
            vecAdd(ang, vibAng, ang);
            setStartPos();
            addPos(pos);
            addAng(ang);
            break;
        }
        m_Step++;
    case STEP_BRAKE_INIT:
        m_Step++;
    case STEP_BRAKE:
        if (m_Count <= m_Time1 + m_Time2 + m_Time3) {
            cVec pos;
            cVec ang;
            f32 way = m_Time1 * m_Time1 * 0.5f;
            vecScale(m_AccelPos, way, pos);
            vecScale(m_AccelAng, way, ang);
            cVec add;
            cVec even;
            f32 time = m_Count - (m_Time1 + m_Time2);
            vecScale(m_SpeedPos, m_Time2, add);
            vecAdd(pos, add, pos);
            vecScale(m_SpeedPos, time, even);
            vecScale(m_BrakePos, time * time * 0.5f, add);
            vecAdd(pos, even, pos);
            vecAdd(pos, add, pos);
            vecScale(m_SpeedAng, m_Time2, add);
            vecAdd(ang, add, ang);
            vecScale(m_SpeedAng, time, even);
            vecScale(m_BrakeAng, time * time * 0.5f, add);
            vecAdd(ang, even, ang);
            vecAdd(ang, add, ang);
            vecAdd(pos, vibPos, pos);
            vecAdd(ang, vibAng, ang);
            setStartPos();
            addPos(pos);
            addAng(ang);
            break;
        }
        m_Step++;
    case STEP_FINISH:
        movePosTo(m_EndPos);
        moveAngTo(m_EndAng);
        m_Step++;
    case STEP_END:
        return 0;
    }
    return 1;
}
