#include "esp37.h"
#include "cHeap.h"
#include "dbEffErr.h"
#include "fpu.h"
#include "include_asm.h"
#include "memory.h"
#include "mtx.h"

esp37::esp37() {
    m_pPoint = 0;
    m_pShape = 0;
    m_pTubePacket[0] = 0;
    m_pTubePacket[1] = 0;
    field_0x36c = 0;
    field_0x370 = 0;
}

esp37::~esp37() {
    if (m_pTubePacket[0]) {
        cHeap::owner(m_pTubePacket[0])->free(m_pTubePacket[0]);
    }
    if (m_pTubePacket[1]) {
        cHeap::owner(m_pTubePacket[1])->free(m_pTubePacket[1]);
    }
    if (field_0x36c) {
        cHeap::owner(field_0x36c)->free(field_0x36c);
    }
    if (field_0x370) {
        cHeap::owner(field_0x370)->free(field_0x370);
    }
    if (m_pShape) {
        cHeap::owner(m_pShape)->free(m_pShape);
    }
}

int esp37::setup(tagEFF_PARAM *pParam) {
    m_StartRadiusX = m_pEst->m_ParamI[0] / 100.0f;
    m_StartRadiusY = m_pEst->m_ParamI[1] / 100.0f;
    m_EndRadiusX = m_pEst->m_ParamI[2] / 100.0f;
    m_EndRadiusY = m_pEst->m_ParamI[3] / 100.0f;
    m_Offset[0].set(m_pEst->m_ParamF[0], m_pEst->m_ParamF[1], m_pEst->m_ParamF[2], 1.0f);
    m_Offset[1].set(m_pEst->m_ParamF[3], m_pEst->m_ParamF[4], m_pEst->m_ParamF[5], 1.0f);
    m_OffsetSpeed.set(m_pEst->m_ParamF[6], m_pEst->m_ParamF[7], m_pEst->m_ParamF[8], 1.0f);
    m_Target = m_Offset[1];
    m_IsMoving = false;
    if (m_OffsetSpeed != ZeroVec) {
        m_IsMoving = true;
        m_Offset[1] = m_Offset[0];
    }
    m_IsToObj[0] = m_pEst->m_ParamB[0] != 0;
    m_IsToObj[1] = m_pEst->m_ParamB[1] != 0;
    m_PartsNo[0] = m_pEst->m_ParamB[2];
    m_PartsNo[1] = m_pEst->m_ParamB[3];
    field_0x318 = m_pEst->m_ParamB[4] != 0;
    m_TubeNum = 1;
    m_RingPointNum = (SIDE_NUM + 1) * 2;
    m_TriangleNum = SIDE_NUM * 2;
    m_SideNum = SIDE_NUM;
    m_VertexNum = SIDE_NUM * 6;
    u32 size = m_VertexNum * sizeof(ESP_STRIP_PACKET::VERTEX) + 0xF0;
    m_pTubePacket[0] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
    if (!m_pTubePacket[0]) {
        return 0;
    }
    m_pTubePacket[1] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
    if (!m_pTubePacket[1]) {
        return 0;
    }
    m_pPoint = (cVec *)_MemoryAlloc(m_RingPointNum * m_TubeNum * sizeof(cVec), 16, EspHeap);
    if (!m_pPoint) {
        return 0;
    }
    m_pShape = (cVec *)_MemoryAlloc((m_RingPointNum + 2) * sizeof(cVec), 16, EspHeap);
    if (!m_pShape) {
        return 0;
    }
    if (m_StartRadiusY == 0.0f) {
        m_StartRadiusY = 0.1f;
    }
    if (m_StartRadiusX == 0.0f) {
        m_StartRadiusX = 0.1f;
    }
    m_pShape[0].set(-m_StartRadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[1].set(-m_StartRadiusX / 1.414f, m_StartRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[2].set(0.0f, m_StartRadiusY, 0.0f, 1.0f);
    m_pShape[3].set(m_StartRadiusX / 1.414f, m_StartRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[4].set(m_StartRadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[5].set(m_StartRadiusX / 1.414f, -m_StartRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[6].set(0.0f, -m_StartRadiusY, 0.0f, 1.0f);
    m_pShape[7].set(-m_StartRadiusX / 1.414f, -m_StartRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[8].set(-m_StartRadiusX, 0.0f, 0.0f, 1.0f);
    if (m_EndRadiusY == 0.0f) {
        m_EndRadiusY = 0.1f;
    }
    if (m_EndRadiusX == 0.0f) {
        m_EndRadiusX = 0.1f;
    }
    m_pShape[9].set(-m_EndRadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[10].set(-m_EndRadiusX / 1.414f, m_EndRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[11].set(0.0f, m_EndRadiusY, 0.0f, 1.0f);
    m_pShape[12].set(m_EndRadiusX / 1.414f, m_EndRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[13].set(m_EndRadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[14].set(m_EndRadiusX / 1.414f, -m_EndRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[15].set(0.0f, -m_EndRadiusY, 0.0f, 1.0f);
    m_pShape[16].set(-m_EndRadiusX / 1.414f, -m_EndRadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[17].set(-m_EndRadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[18].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pShape[19].set(0.0f, 0.0f, 0.0f, 1.0f);
    if (m_IsToObj[0] || m_IsToObj[1]) {
        if (!m_pObj) {
            printEffErr(this, "esp36 : Parent Ptr is NULL!");
            return 0;
        }
        for (int i = 0; i < 2; i++) {
            if (m_IsToObj[i] && m_PartsNo[i] != -1 && !m_pObj->getParts(m_PartsNo[i])) {
                printEffErr(this, "esp36 : ParentNo0[%d] is INVALID!", m_PartsNo[i]);
                return 0;
            }
        }
    }
    return 1;
}

void esp37::update() {
    espBase::update();
    if (m_IsMoving) {
        m_Offset[1] += m_OffsetSpeed;
        if (m_OffsetSpeed.x > 0.0f) {
            if (m_Offset[1].x > m_Target.x) {
                m_Offset[1].x = m_Target.x;
            }
        }
        if (m_OffsetSpeed.y > 0.0f) {
            if (m_Offset[1].y > m_Target.y) {
                m_Offset[1].y = m_Target.y;
            }
        }
        if (m_OffsetSpeed.z > 0.0f) {
            if (m_Offset[1].z > m_Target.z) {
                m_Offset[1].z = m_Target.z;
            }
        }
        if (m_OffsetSpeed.x < 0.0f) {
            if (m_Offset[1].x < m_Target.x) {
                m_Offset[1].x = m_Target.x;
            }
        }
        if (m_OffsetSpeed.y < 0.0f) {
            if (m_Offset[1].y < m_Target.y) {
                m_Offset[1].y = m_Target.y;
            }
        }
        if (m_OffsetSpeed.z < 0.0f) {
            if (m_Offset[1].z < m_Target.z) {
                m_Offset[1].z = m_Target.z;
            }
        }
        f32 length[2];
        f32 radius[2];
        length[0] = capVu0LengthAB(m_Offset[0], m_Target);
        length[1] = capVu0LengthAB(m_Offset[0], m_Offset[1]);
        f32 rate = length[1] / length[0];
        radius[0] = m_StartRadiusX + (m_EndRadiusX - m_StartRadiusX) * rate;
        radius[1] = m_StartRadiusY + (m_EndRadiusY - m_StartRadiusY) * rate;
        m_pShape[9].set(-radius[0], 0.0f, 0.0f, 1.0f);
        m_pShape[10].set(-radius[0] / 1.414f, radius[1] / 1.414f, 0.0f, 1.0f);
        m_pShape[11].set(0.0f, radius[1], 0.0f, 1.0f);
        m_pShape[12].set(radius[0] / 1.414f, radius[1] / 1.414f, 0.0f, 1.0f);
        m_pShape[13].set(radius[0], 0.0f, 0.0f, 1.0f);
        m_pShape[14].set(radius[0] / 1.414f, -radius[1] / 1.414f, 0.0f, 1.0f);
        m_pShape[15].set(0.0f, -radius[1], 0.0f, 1.0f);
        m_pShape[16].set(-radius[0] / 1.414f, -radius[1] / 1.414f, 0.0f, 1.0f);
        m_pShape[17].set(-radius[0], 0.0f, 0.0f, 1.0f);
        if (m_Offset[1] == m_Target) {
            m_IsMoving = false;
            m_pShape[9].set(-m_EndRadiusX, 0.0f, 0.0f, 1.0f);
            m_pShape[10].set(-m_EndRadiusX / 1.414f, m_EndRadiusY / 1.414f, 0.0f, 1.0f);
            m_pShape[11].set(0.0f, m_EndRadiusY, 0.0f, 1.0f);
            m_pShape[12].set(m_EndRadiusX / 1.414f, m_EndRadiusY / 1.414f, 0.0f, 1.0f);
            m_pShape[13].set(m_EndRadiusX, 0.0f, 0.0f, 1.0f);
            m_pShape[14].set(m_EndRadiusX / 1.414f, -m_EndRadiusY / 1.414f, 0.0f, 1.0f);
            m_pShape[15].set(0.0f, -m_EndRadiusY, 0.0f, 1.0f);
            m_pShape[16].set(-m_EndRadiusX / 1.414f, -m_EndRadiusY / 1.414f, 0.0f, 1.0f);
            m_pShape[17].set(-m_EndRadiusX, 0.0f, 0.0f, 1.0f);
        }
    }
    cVec pos[2];
    cMatrix rot;
    cVec offset;
    int i;
    for (i = 0; i < 2; i++) {
        if (m_IsToObj[i]) {
            offset = m_Offset[i];
            if (m_PartsNo[i] == -1) {
                cMatrix mtx(m_pObj->m_Mtx);
                mtx.m[3][0] = mtx.m[3][1] = mtx.m[3][2] = 0.0f;
                sceVu0ApplyMatrix(offset, mtx, offset);
                pos[i] = m_pObj->cParts::getWorldTranslation() + offset;
            } else {
                cParts *pParts = m_pObj->getParts(m_PartsNo[i]);
                if (pParts) {
                    cMatrix mtx(pParts->m_Mtx);
                    mtx.m[3][0] = mtx.m[3][1] = mtx.m[3][2] = 0.0f;
                    sceVu0ApplyMatrix(offset, mtx, offset);
                    pos[i] = pParts->getWorldTranslation() + offset;
                }
            }
        } else {
            pos[i] = m_Offset[i] + getWorldTranslation();
        }
    }
    cVec dir = pos[1] - pos[0];
    f32 lengthXZ = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
    f32 length = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    memcpy(m_pPoint, m_pShape, m_RingPointNum * 128 >> 3);
    for (i = m_RingPointNum / 2; i < m_RingPointNum; i++) {
        m_pPoint[i].z = length;
    }
    rot.setUnit();
    sceVu0RotMatrixX(rot, rot, -capVu0Atan2(dir.y, lengthXZ));
    sceVu0RotMatrixY(rot, rot, capVu0Atan2(dir.x, dir.z));
    sceVu0CopyVector(rot[3], pos[0]);
    for (i = 0; i < m_RingPointNum; i++) {
        m_pPoint[i] *= rot;
    }
}

INCLUDE_ASM(Trans__5esp37);
