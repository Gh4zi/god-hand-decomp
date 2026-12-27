#include <new>
#include "cOm52.h"
#include "bit.h"
#include "cEmBase.h"
#include "cEmManage.h"
#include "cPlBase.h"
#include "fpu.h"
#include "mtx.h"
#include "turn.h"

static void (cOm52::*R0_func[])() = {
    &cOm52::R0_wait,
    &cOm52::R0_die
};

cOm52::cOm52() {
}

cOm52::~cOm52() {
}

int cOm52::Initialize() {
    cOmBase::Initialize();
    bitOn(m_OmFlag, OM_FLAG_CALC_ALWAYS);
    return 1;
}

void cOm52::Move() {
    if (moveBegin()) {
        (this->*R0_func[m_Rno0])();
        moveEnd();
    }
}

void cOm52::R0_wait() {
    movePoints();
}

void cOm52::R0_die() {
    dieCommon();
}

void cOm52::movePoints() {
    sceVu0InversMatrix(m_InvMtx.m, m_Mtx.m);
    resetPoints();
    pushPoints(cVec(*Getplayer()->m_pPos), 0.5f);
    for (EM_NODE *pNode = g_EmManage.getEmTop(); pNode; pNode = pNode->m_pNext) {
        if (pNode->m_pEm) {
            pushPoints(*pNode->m_pEm->m_pPos, 0.5f);
        }
    }
}

void cOm52::resetPoints() {
    for (u32 i = 1; i < POINT_NUM - 1; i++) {
        cParts *pParts = getParts(i);
        if (pParts) {
            m_Speed[i] = pParts->m_pLocalPos->z - m_PosZ[i];
            m_PosZ[i] = pParts->m_pLocalPos->z;
            if (pParts->m_pLocalPos->z > 0.0f) {
                m_Speed[i] -= 0.1f;
            }
            if (pParts->m_pLocalPos->z < 0.0f) {
                m_Speed[i] += 0.1f;
            }
            pParts->m_pLocalPos->z += m_Speed[i];
            pParts->m_pLocalPos->z = 0.0f;
            m_IsFix[i] = 0;
        }
    }
    m_IsFix[0] = 1;
    m_IsFix[POINT_NUM - 1] = 1;
}

void cOm52::pushPoints(const cVec &pos, f32 radius) {
    cVec local;
    if (radius <= 0.0f) {
        return;
    }
    local = m_InvMtx * pos;
    if (local.z > radius * 3.0f || local.z < -radius) {
        return;
    }
    if (local.x > radius + 8.0f || local.x < -(radius + 8.0f)) {
        return;
    }
    if (local.y > 3.0f || local.y < -1.0f) {
        return;
    }

    /* where the band leaves the body to the two posts */
    cVec right;
    cVec left;
    cMatrix mtx;
    cVec dir;
    f32 length;
    f32 ang;
    f32 rightWidth;
    f32 leftWidth;
    right.set(8.0f, 0.0f, 0.0f);
    if (local.x + radius < 8.0f) {
        dir = right - local;
        dir.y = 0.0f;
        length = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
        ang = capVu0Acos(radius / length);
        rightWidth = right.x - local.x;
        rightWidth = absF(rightWidth);
        dir = dir.normalize();
        dir *= radius;
        MtxInitRotY(mtx, -ang);
        dir *= mtx;
        right = dir + local;
    } else {
        rightWidth = 0.0f;
        right.x = local.x + 2.0f * radius;
    }
    left.set(-8.0f, 0.0f, 0.0f);
    if (local.x - radius > -8.0f) {
        dir = left - local;
        dir.y = 0.0f;
        length = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
        ang = capVu0Acos(radius / length);
        leftWidth = left.x - local.x;
        leftWidth = absF(leftWidth);
        dir = dir.normalize();
        dir *= radius;
        MtxInitRotY(mtx, ang);
        dir *= mtx;
        left = dir + local;
    } else {
        leftWidth = 0.0f;
        left.x = local.x - 2.0f * radius;
    }

    f32 x = -7.5f;
    f32 rate = 1.0f / radius;
    for (u32 i = 1; i < POINT_NUM - 1; i++, x += 0.5f) {
        cParts *pParts = getParts(i);
        if (pParts) {
            f32 z;
            f32 len;
            if (right.x < x) {
                len = 8.0f - x;
                z = right.z * absF(len) / rightWidth;
                if (pParts->m_pLocalPos->z < z) {
                    pParts->m_pLocalPos->z = z;
                }
            } else if (left.x > x) {
                len = -8.0f - x;
                z = left.z * absF(len) / leftWidth;
                if (pParts->m_pLocalPos->z < z) {
                    pParts->m_pLocalPos->z = z;
                    m_PosZ[i] = pParts->m_pLocalPos->z;
                }
            } else {
                len = capVu0Sin(capVu0Acos((x - local.x) * rate)) * radius;
                z = len + local.z;
                if (pParts->m_pLocalPos->z < z) {
                    pParts->m_pLocalPos->z = z;
                    m_PosZ[i] = pParts->m_pLocalPos->z;
                }
            }
        }
    }
}
