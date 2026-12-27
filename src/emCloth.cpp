#include "emCloth.h"
#include "cObj.h"
#include "include_asm.h"
#include "mtx.h"

INCLUDE_ASM(EmClothInit__F6eObjIdP4cObjP8PEN_INFOP10CLOTH_INFO);

void EmClothMove(eObjId id, cObj *obj, PEN_INFO *pen, CLOTH_INFO *cloth) {
    if (obj && pen && cloth) {
        cMatrix mtx;
        cVec wind;
        switch (id) {
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            MtxInitRotY(mtx, obj->m_Rot.y);
            wind.x = 0.02f;
            wind.y = 0.02f;
            wind.z = -0.02f;
            wind *= mtx;
            cloth->m_Wind = wind;
            break;
        }
        ClothMove(obj, cloth, pen);
    }
}

void EmClothSetBody(cObj *pBody, CLOTH_INFO *cloth) {
    if (pBody && cloth) {
        cloth->m_pBody = pBody;
    }
}

INCLUDE_ASM(func_002DF950);

INCLUDE_ASM(func_002E0AB8);
