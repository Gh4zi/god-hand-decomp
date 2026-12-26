#include "cOmSub.h"
#include "cObj.h"
#include "include_asm.h"
#include "rnd.h"

INCLUDE_ASM(move__6cOmSub);

INCLUDE_ASM(move1__6cOmSub);

int cOmSub::move2() {
    return 1;
}

INCLUDE_ASM(move3__6cOmSub);

INCLUDE_ASM(initMove1_pos__6cOmSubP4cObjiUiRC4cVecff);

void cOmSub::setMove1_pos(u32 time, const cVec &move, f32 begin, f32 end) {
    setMove1(time, move, m_BaseAng, FLAG_KEEP_ANG, begin, end);
}

INCLUDE_ASM(initMove1_ang__6cOmSubP4cObjiUiRC4cVecffUi);

void cOmSub::setMove1_ang(u32 time, const cVec &move, f32 begin, f32 end, u32 flag) {
    setMove1(time, m_BasePos, move, flag | FLAG_KEEP_POS, begin, end);
}

void cOmSub::setMove1(u32 time, const cVec &movePos, const cVec &moveAng, u32 flag, f32 begin, f32 end) {
    m_Flag = flag;
    m_Type = TYPE_1;
    m_Step = STEP_INIT;
    m_Time0 = time;
    m_MovePos = movePos;
    m_MoveAng = moveAng;
    m_RateBeginOrg = begin;
    m_RateEndOrg = end;
    m_RateBegin = begin;
    m_RateEnd = end;
    calcStartEnd();
    setStartPos();
    setReverse(false);
}

INCLUDE_ASM(initMove3_y__6cOmSubP4cObjiRC4cVecfff);

void cOmSub::setMove3_y(const cVec &speed, f32 accel, f32 height, f32 bounce) {
    m_Type = TYPE_3;
    m_Flag = FLAG_GROUND;
    m_Step = STEP3_INIT;
    m_MovePos.set(0.0f, height, 0.0f);
    m_AccelPos.set(0.0f, accel, 0.0f);
    m_SpeedPos = speed;
    m_BounceRate = bounce;
    calcStartEnd();
    setStartPos();
}

void cOmSub::getVibration(cVec &pos, cVec &ang) {
    if (m_Flag & FLAG_VIBRATION) {
        pos = m_MovePos;
        ang = m_MoveAng;
        if (pos.x != 0.0f || pos.y != 0.0f || pos.z != 0.0f) {
            pos = pos.normalize();
        }
        if (ang.x != 0.0f || ang.y != 0.0f || ang.z != 0.0f) {
            ang = ang.normalize();
        }
        pos = pos * 0.01f;
        ang = ang * (PI / 180.0f);
        if (m_Count <= m_VibBegin) {
            pos = pos * (fRand1_1() * m_VibRateBegin);
            ang = ang * (fRand1_1() * m_VibRateBegin);
        } else if (m_Count > m_Time0 - m_VibEnd) {
            pos = pos * (fRand1_1() * m_VibRateEnd);
            ang = ang * (fRand1_1() * m_VibRateEnd);
        } else {
            pos = pos * (fRand1_1() * m_VibRate);
            ang = ang * (fRand1_1() * m_VibRate);
        }
    } else {
        pos.set(0.0f, 0.0f, 0.0f);
        ang.set(0.0f, 0.0f, 0.0f);
    }
}

INCLUDE_ASM(calcStartEnd__6cOmSub);

INCLUDE_ASM(setStartPos__6cOmSub);

INCLUDE_ASM(setEndPos__6cOmSub);

void cOmSub::setReverse(bool on) {
    if (on == true) {
        m_Reverse = 1;
    } else {
        m_Reverse = 0;
    }
    m_Step = STEP_INIT;
    if (on == true) {
        m_RateBegin = m_RateEndOrg;
        m_RateEnd = m_RateBeginOrg;
    } else {
        m_RateBegin = m_RateBeginOrg;
        m_RateEnd = m_RateEndOrg;
    }
    calcStartEnd();
    setStartPos();
    if (m_pObj) {
        m_pObj->calcParts();
        for (u32 i = 0; i < 8; i++) {
            if (m_pChild[i]) {
                m_pChild[i]->calcParts();
            }
        }
    }
}

INCLUDE_ASM(setVibration__6cOmSubUiUifff);
