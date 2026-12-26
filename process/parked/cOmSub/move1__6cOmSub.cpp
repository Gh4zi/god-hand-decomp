/* move1__6cOmSub, 74%. The five sums are right; what is left comes from addPos / addAng / the last two blocks, see setStartPos. */

int cOmSub::move1() {
    m_Count += g_EmManage.GetSpeedRate();
    cVec vibPos;
    cVec vibAng;
    getVibration(vibPos, vibAng);
    switch (m_Step) {
    case STEP_INIT: {
        f32 sum = m_RateBegin + m_RateEnd;
        if (sum > 1.0f) {
            m_RateEnd /= sum;
            m_RateBegin /= sum;
        }
        sum = m_RateBegin + m_RateEnd;
        m_Time1 = m_Time0 * m_RateBegin;
        m_Time3 = m_Time0 * m_RateEnd;
        m_Time2 = m_Time0 - (m_Time1 + m_Time3);
        f32 rate = (1.0f - sum) / ((1.0f - sum) + sum * 0.5f);

        cVec evenPos;
        cVec allPos;
        allPos = m_EndPos - m_StartPos;
        evenPos = allPos * rate;
        cVec evenAng;
        cVec allAng;
        allAng = m_EndAng - m_StartAng;
        evenAng = allAng * rate;

        cVec restPos;
        cVec beginPos;
        cVec endPos;
        if (sum > 0.0f) {
            restPos = allPos - evenPos;
            beginPos = restPos * (m_RateBegin / sum);
            endPos = restPos - beginPos;
        } else {
            beginPos.set(0.0f, 0.0f, 0.0f);
            endPos.set(0.0f, 0.0f, 0.0f);
        }
        cVec restAng;
        cVec beginAng;
        cVec endAng;
        if (sum > 0.0f) {
            restAng = allAng - evenAng;
            beginAng = restAng * (m_RateBegin / sum);
            endAng = restAng - beginAng;
        } else {
            beginAng.set(0.0f, 0.0f, 0.0f);
            endAng.set(0.0f, 0.0f, 0.0f);
        }

        if (m_Time1 > 0.0f) {
            m_AccelPos = beginPos * (2.0f / (m_Time1 * m_Time1));
            m_AccelAng = beginAng * (2.0f / (m_Time1 * m_Time1));
        } else {
            m_AccelPos.set(0.0f, 0.0f, 0.0f);
            m_AccelAng.set(0.0f, 0.0f, 0.0f);
        }
        if (m_Time3 > 0.0f) {
            m_BrakePos = endPos * (-2.0f / (m_Time3 * m_Time3));
            m_BrakeAng = endAng * (-2.0f / (m_Time3 * m_Time3));
        } else {
            m_BrakePos.set(0.0f, 0.0f, 0.0f);
            m_BrakeAng.set(0.0f, 0.0f, 0.0f);
        }
        if (m_Time2 > 0.0f) {
            m_SpeedPos = evenPos / m_Time2;
            m_SpeedAng = evenAng / m_Time2;
        } else {
            m_SpeedPos = m_AccelPos * m_Time1;
            m_SpeedAng = m_AccelAng * m_Time1;
        }
        m_Count = 1.0f;
        m_Step++;
    }
    case STEP_BEGIN:
        if (m_Count <= m_Time1) {
            cVec pos;
            cVec ang;
            f32 way = m_Count * m_Count * 0.5f;
            pos = m_AccelPos * way;
            ang = m_AccelAng * way;
            pos = pos + vibPos;
            ang = ang + vibAng;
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
            pos = m_AccelPos * way;
            ang = m_AccelAng * way;
            cVec add;
            f32 time = m_Count - m_Time1;
            add = m_SpeedPos * time;
            pos = pos + add;
            add = m_SpeedAng * time;
            ang = ang + add;
            pos = pos + vibPos;
            ang = ang + vibAng;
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
            pos = m_AccelPos * way;
            ang = m_AccelAng * way;
            cVec add;
            cVec even;
            f32 time = m_Count - (m_Time1 + m_Time2);
            add = m_SpeedPos * m_Time2;
            pos = pos + add;
            even = m_SpeedPos * time;
            add = m_BrakePos * (time * time * 0.5f);
            pos = pos + even;
            pos = pos + add;
            add = m_SpeedAng * m_Time2;
            ang = ang + add;
            even = m_SpeedAng * time;
            add = m_BrakeAng * (time * time * 0.5f);
            ang = ang + even;
            ang = ang + add;
            pos = pos + vibPos;
            ang = ang + vibAng;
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
