#include "esp37.h"
#include "cHeap.h"
#include "include_asm.h"

esp37::esp37() {
    m_pPoint = 0;
    field_0x360 = 0;
    field_0x364 = 0;
    field_0x368 = 0;
    field_0x36c = 0;
    field_0x370 = 0;
}

esp37::~esp37() {
    if (field_0x364) {
        cHeap::owner(field_0x364)->free(field_0x364);
    }
    if (field_0x368) {
        cHeap::owner(field_0x368)->free(field_0x368);
    }
    if (field_0x36c) {
        cHeap::owner(field_0x36c)->free(field_0x36c);
    }
    if (field_0x370) {
        cHeap::owner(field_0x370)->free(field_0x370);
    }
    if (field_0x360) {
        cHeap::owner(field_0x360)->free(field_0x360);
    }
}

INCLUDE_ASM(setup__5esp37P12tagEFF_PARAM);

INCLUDE_ASM(update__5esp37);

INCLUDE_ASM(Trans__5esp37);
