#include <new>
#include "memory.h"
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

int esp03::setup(tagEFF_PARAM *pParam) {
    m_RadiusX = m_pEst->m_ParamF[0];
    m_RadiusY = m_pEst->m_ParamF[1];
    int param = m_pEst->m_ParamB[0];
    m_RingPointNum = param + 1;
    field_0x328 = m_pEst->m_ParamB[1] != 0;
    param = m_pEst->m_ParamB[2];
    m_ArmNo = param;
    m_TubeNum = TUBE_NUM;
    m_BallNum = BALL_NUM;
    m_RingPointNum = TUBE_POINT_NUM;
    m_TriangleNum = SIDE_NUM * 2;
    m_SideNum = SIDE_NUM;
    u32 quadNum = BALL_DIV_NUM * BALL_DIV_NUM;
    m_BallPointNum = quadNum * 4;
    m_BallQuadNum = quadNum;
    m_BallTriangleNum = quadNum * 2;
    m_BallVertexNum = m_BallQuadNum * m_BallNum * 6;
    m_TubeVertexNum = m_SideNum * m_TubeNum * 6;
    u32 size = (m_TubeVertexNum + m_BallVertexNum) * sizeof(ESP_STRIP_PACKET::VERTEX) + 0xF0;
    m_pArmPacket[0] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
    if (!m_pArmPacket[0]) {
        return 0;
    }
    m_pArmPacket[1] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
    if (!m_pArmPacket[1]) {
        return 0;
    }
    m_pPoint = (cVec *)_MemoryAlloc(m_RingPointNum * m_TubeNum * sizeof(cVec), 16, EspHeap);
    if (!m_pPoint) {
        return 0;
    }
    m_pShape = (cVec *)_MemoryAlloc((m_RingPointNum * 2 + m_BallNum) * sizeof(cVec), 16, EspHeap);
    if (!m_pShape) {
        return 0;
    }
    m_RadiusX = m_RadiusY = 0.1f;
    m_pShape[0].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[1].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[2].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[3].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[4].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[5].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[6].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[7].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[8].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[9].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[10].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[11].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[12].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[13].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[14].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[15].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[16].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[17].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[18].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[19].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[20].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[21].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[22].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[23].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[24].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[25].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[26].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_RadiusX = m_RadiusY = 0.075f;
    m_pShape[27].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[28].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[29].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[30].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[31].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[32].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[33].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[34].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[35].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[JOINT_NO].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pShape[JOINT_NO + 1].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pShape[JOINT_NO + 2].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pBallShape = (cVec *)_MemoryAlloc(m_BallPointNum * (BALL_NUM * sizeof(cVec)), 16, EspHeap);
    if (!m_pBallShape) {
        return 0;
    }
    m_pPoint2 = (cVec *)_MemoryAlloc(m_BallVertexNum * sizeof(cVec), 16, EspHeap);
    if (!m_pPoint2) {
        return 0;
    }
    f32 radius[BALL_NUM] = {0.115f, 0.1f, 0.075f};
    int div = BALL_DIV_NUM;
    int no = 0;
    for (u32 i = 0; i < BALL_NUM; i++) {
        for (int j = -div / 2 + 1; j < div / 2 + 1; j++) {
            f32 y0;
            f32 ang0 = (j - 1) * PI / div;
            y0 = capVu0Sin(Adjust_theta(ang0)) * radius[i];
            f32 ang1 = j * PI / div;
            f32 y1 = capVu0Sin(Adjust_theta(ang1)) * radius[i];
            f32 radius0 = capVu0Cos(Adjust_theta(ang0)) * radius[i];
            f32 radius1 = capVu0Cos(Adjust_theta(ang1)) * radius[i];
            for (int k = 0; k < div; k++) {
                f32 angle0 = (k + 0.0f + (j & 1) * 0.5f) / div * (PI * 2.0f) - PI;
                f32 sin0 = capVu0Sin(Adjust_theta(angle0));
                f32 cos0 = capVu0Cos(Adjust_theta(angle0));
                f32 angle1 = (k + 0.5f + (j & 1) * 0.5f) / div * (PI * 2.0f) - PI;
                f32 sin1 = capVu0Sin(Adjust_theta(angle1));
                f32 cos1 = capVu0Cos(Adjust_theta(angle1));
                f32 angle2 = (k + 1.0f + (j & 1) * 0.5f) / div * (PI * 2.0f) - PI;
                f32 sin2 = capVu0Sin(Adjust_theta(angle2));
                f32 cos2 = capVu0Cos(Adjust_theta(angle2));
                f32 angle3 = (k + 1.5f + (j & 1) * 0.5f) / div * (PI * 2.0f) - PI;
                f32 sin3 = capVu0Sin(Adjust_theta(angle3));
                f32 cos3 = capVu0Cos(Adjust_theta(angle3));
                m_pBallShape[no++] = cVec(sin0 * radius1, y1, cos0 * radius1);
                m_pBallShape[no++] = cVec(sin1 * radius0, y0, cos1 * radius0);
                m_pBallShape[no++] = cVec(sin2 * radius1, y1, cos2 * radius1);
                m_pBallShape[no++] = cVec(sin3 * radius0, y0, cos3 * radius0);
            }
            int half = div / 2; /* FAKE: not used, keeps the end of the loop apart from its first test */
        }
    }
    return 1;
}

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
