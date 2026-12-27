#include <new>
#include "esp03.h"
#include "cHeap.h"
#include "cObj.h"
#include "fpu.h"
#include "libvu0.h"
#include "mtx.h"
#include "string.h"
#include "include_asm.h"

esp03::esp03() {
    m_pPoint = 0;
    m_pShape = 0;
    m_pBallShape = 0;
    m_pArmPacket[0] = 0;
    m_pArmPacket[1] = 0;
    field_0x338 = 0;
    field_0x33c = 0;
}

esp03::~esp03() {
    if (m_pArmPacket[0]) {
        cHeap::owner(m_pArmPacket[0])->free(m_pArmPacket[0]);
    }
    if (m_pArmPacket[1]) {
        cHeap::owner(m_pArmPacket[1])->free(m_pArmPacket[1]);
    }
    if (field_0x338) {
        cHeap::owner(field_0x338)->free(field_0x338);
    }
    if (field_0x33c) {
        cHeap::owner(field_0x33c)->free(field_0x33c);
    }
    if (m_pBallShape) {
        cHeap::owner(m_pBallShape)->free(m_pBallShape);
    }
    if (m_pShape) {
        cHeap::owner(m_pShape)->free(m_pShape);
    }
}

INCLUDE_ASM(setup__5esp03P12tagEFF_PARAM);

void esp03::update() {
    espBase::update();
    if (!m_pObj) {
        return;
    }
    cVec start;
    cVec end;
    cMatrix rot;
    cVec offset;
    u32 i;
    cParts *pParts;
    switch (m_ArmNo) {
    case 0:
    default: {
        cParts *pStart = m_pObj->getParts(7);
        pParts = pStart;
        start = pParts->getWorldTranslation();
        cParts *pMiddle = m_pObj->getParts(8);
        pParts = pMiddle;
        end = pParts->getWorldTranslation();
        break;
    }
    case 1: {
        cParts *pStart = m_pObj->getParts(13);
        pParts = pStart;
        start = pParts->getWorldTranslation();
        cParts *pMiddle = m_pObj->getParts(14);
        pParts = pMiddle;
        end = pParts->getWorldTranslation();
        break;
    }
    }
    cVec dir = end - start;
    f32 lengthXZ = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
    f32 length = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    memcpy(m_pPoint, m_pShape, m_RingPointNum * 128 >> 3);
    for (i = m_RingPointNum / 2; i < m_RingPointNum; i++) {
        m_pPoint[i].z = length;
    }
    rot.setUnit();
    sceVu0RotMatrixX(rot, rot, -capVu0Atan2(dir.y, lengthXZ));
    sceVu0RotMatrixY(rot, rot, capVu0Atan2(dir.x, dir.z));
    sceVu0CopyVector(rot[3], start);
    for (i = 0; i < m_RingPointNum; i++) {
        m_pPoint[i] *= rot;
    }
    if (m_TubeNum > 1) {
        switch (m_ArmNo) {
        case 0:
        default: {
            cParts *pMiddle = m_pObj->getParts(8);
            pParts = pMiddle;
            start = pParts->getWorldTranslation();
            offset.set(-0.05f, 0.0f, 0.0f);
            offset *= m_pObj->getParts(10)->m_Mtx;
            end = offset;
            break;
        }
        case 1: {
            cParts *pMiddle = m_pObj->getParts(14);
            pParts = pMiddle;
            start = pParts->getWorldTranslation();
            offset.set(0.05f, 0.0f, 0.0f);
            offset *= m_pObj->getParts(16)->m_Mtx;
            end = offset;
            break;
        }
        }
        dir = end - start;
        lengthXZ = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
        length = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        u32 size = m_RingPointNum * 128 >> 3;
        memcpy(m_pPoint + m_RingPointNum, m_pShape + m_RingPointNum, size);
        for (i = m_RingPointNum / 2; i < m_RingPointNum; i++) {
            m_pPoint[i + m_RingPointNum].z = length;
        }
        rot.setUnit();
        sceVu0RotMatrixX(rot, rot, -capVu0Atan2(dir.y, lengthXZ));
        sceVu0RotMatrixY(rot, rot, capVu0Atan2(dir.x, dir.z));
        sceVu0CopyVector(rot[3], start);
        for (i = 0; i < m_RingPointNum; i++) {
            m_pPoint[i + m_RingPointNum] *= rot;
        }
    }
    switch (m_ArmNo) {
    case 0:
    default: {
        cParts *pStart = m_pObj->getParts(7);
        pParts = pStart;
        m_pShape[JOINT_NO] = pParts->getWorldTranslation();
        cParts *pMiddle = m_pObj->getParts(8);
        pParts = pMiddle;
        m_pShape[JOINT_NO + 1] = pParts->getWorldTranslation();
        offset.set(-0.05f, 0.0f, 0.0f);
        offset *= m_pObj->getParts(10)->m_Mtx;
        m_pShape[JOINT_NO + 2] = offset;
        break;
    }
    case 1: {
        cParts *pStart = m_pObj->getParts(13);
        pParts = pStart;
        m_pShape[JOINT_NO] = pParts->getWorldTranslation();
        cParts *pMiddle = m_pObj->getParts(14);
        pParts = pMiddle;
        m_pShape[JOINT_NO + 1] = pParts->getWorldTranslation();
        offset.set(0.05f, 0.0f, 0.0f);
        offset *= m_pObj->getParts(16)->m_Mtx;
        m_pShape[JOINT_NO + 2] = offset;
        break;
    }
    }
    int ballNo[BALL_NUM] = {0, 1, 2}; /* the ball of each joint */
    for (u32 j = 0; j < m_BallNum; j++) {
        const int *pBall = &ballNo[j];
        u32 no = getBallPointNo(j, 6);
        u32 shapeNo = getBallPointNo(*pBall, 4);
        for (i = 0; i < m_BallQuadNum; i++) {
            m_pPoint2[no] = m_pBallShape[shapeNo] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 1] = m_pBallShape[shapeNo + 1] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 2] = m_pBallShape[shapeNo + 2] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 3] = m_pBallShape[shapeNo + 1] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 4] = m_pBallShape[shapeNo + 2] + m_pShape[JOINT_NO + j];
            m_pPoint2[no + 5] = m_pBallShape[shapeNo + 3] + m_pShape[JOINT_NO + j];
            shapeNo += 4;
            no += 6;
        }
    }
}

INCLUDE_ASM(Trans__5esp03);
