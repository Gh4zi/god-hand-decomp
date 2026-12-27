#include <new>
#include "esp03.h"
#include "cHeap.h"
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

INCLUDE_ASM(update__5esp03);

INCLUDE_ASM(Trans__5esp03);
