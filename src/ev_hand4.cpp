#include <new>

#include "cCoreSave.h"
#include "cEvent.h"
#include "cObj.h"
#include "objId.h"
#include "setScrollFlagScrollLayer.h"
#include "types.h"

enum {
    LAYER_30 = 30,
    LAYER_31 = 31 /* in place of the other one when Olivia has other clothes */
};

static void event34Move(int cut, f32 frame);
static void event34MoveObj(cObj *pObj, u8 no, int cut, f32 frame);

void event34Init() {
    Event.setExtraPlayMove(event34Move);
    Event.setExtraPlayMoveObj(event34MoveObj);
}

static void event34Move(int cut, f32 frame) {
    if (frame == 0.0f) {
        switch (cut) {
        case 0:
        case 14:
        case 23:
            displayScrollLayer(LAYER_30, false);
            displayScrollLayer(LAYER_31, false);
            break;
        case 13:
        case 22:
            if (CoreSave.GetOliviaCostumeNo()) {
                displayScrollLayer(LAYER_30, false);
                displayScrollLayer(LAYER_31, true);
            } else {
                displayScrollLayer(LAYER_30, true);
                displayScrollLayer(LAYER_31, false);
            }
            break;
        }
    }
}

/* which of their hands the people have */
static void event34MoveObj(cObj *pObj, u8 no, int cut, f32 frame) {
    if (pObj) {
        switch (pObj->m_Id) {
        case OBJ_ID_EL00:
            if (cut < 13) {
                pObj->setMeshDisplay("RH_00", false);
                pObj->setMeshDisplay("z_GH_00", false);
                pObj->setMeshDisplay("RH_01", true);
                pObj->setMeshDisplay("LH_00", false);
                pObj->setMeshDisplay("LH_01", true);
                pObj->setMeshDisplay("LH_02", false);
            } else {
                pObj->setMeshDisplay("RH_00", true);
                pObj->setMeshDisplay("z_GH_00", true);
                pObj->setMeshDisplay("RH_01", false);
                pObj->setMeshDisplay("LH_00", false);
                pObj->setMeshDisplay("LH_01", false);
                pObj->setMeshDisplay("LH_02", true);
            }
            break;
        case OBJ_ID_EL02:
            if (cut < 13) {
                pObj->setMeshDisplay("RH_00", false);
                pObj->setMeshDisplay("RH_01", true);
                pObj->setMeshDisplay("LH_00", false);
                pObj->setMeshDisplay("LH_01", true);
                pObj->setMeshDisplay("LH_02", false);
            } else {
                pObj->setMeshDisplay("RH_00", true);
                pObj->setMeshDisplay("RH_01", false);
                pObj->setMeshDisplay("LH_00", false);
                pObj->setMeshDisplay("LH_01", false);
                pObj->setMeshDisplay("LH_02", true);
            }
            break;
        case OBJ_ID_EL26:
            pObj->setMeshDisplay("z_10", false);
            pObj->setMeshDisplay("z_05", false);
            break;
        }
    }
}
