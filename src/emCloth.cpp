#include "emCloth.h"
#include "include_asm.h"

INCLUDE_ASM(EmClothInit__F6eObjIdP4cObjP8PEN_INFOP10CLOTH_INFO);

INCLUDE_ASM(EmClothMove__F6eObjIdP4cObjP8PEN_INFOP10CLOTH_INFO);

void EmClothSetBody(cObj *pBody, CLOTH_INFO *cloth) {
    if (pBody && cloth) {
        cloth->m_pBody = pBody;
    }
}

INCLUDE_ASM(func_002DF950);

INCLUDE_ASM(func_002E0AB8);
