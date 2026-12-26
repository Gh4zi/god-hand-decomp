#include "cMotCamera.h"
#include "include_asm.h"
#include "cParts.h"
#include "motion.h"
#include "mtx.h"
#include "Sys.h"

void cMotCamera::calc() {
    if (!(Sys.m_StopFlag[0] & cSys::STOPFLAG_CAMERA)) {
        moveMotion();
    }
}

void cMotCamera::reset() {
    cCamera::reset();
    field_0x1c0 = 0;
}

void cMotCamera::setMotion(u32 data, cParts *parts, cVec *pos, f32 angY, int interp, bool leave) {
    m_pMotion = (MOTION_DATA *)data;
    m_pParts = parts;
    m_Frame = 0.0f;
    m_Speed = 1.0f;
    m_Offset = pos ? *pos : cVec(0.0f, 0.0f, 0.0f);
    m_InterpTime = interp;
    m_Flag = 0;
    m_OffsetRot.set(0.0f, angY, 0.0f);
    setMode(MODE_MOTION);
    if (leave) {
        m_Flag |= 1 << FLAG_LEAVE;
    }
}

INCLUDE_ASM(moveMotion__10cMotCamera);
