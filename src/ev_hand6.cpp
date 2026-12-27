#include <new>

#include "cEvent.h"
#include "cObj.h"
#include "objId.h"
#include "types.h"

static void event8aMoveObj(cObj *pObj, u8 no, int cut, f32 frame);

void event8aInit() {
    Event.setExtraPlayMoveObj(event8aMoveObj);
}

/* which of their hands three people have */
static void event8aMoveObj(cObj *pObj, u8 no, int cut, f32 frame) {
    if (pObj) {
        switch (pObj->m_Id) {
        case OBJ_ID_EL25:
        case OBJ_ID_EL27:
            pObj->setMeshDisplay("LH_02", false);
            if (cut >= 3) {
                if (cut == 3 && !(frame >= 10.0f)) {
                    pObj->setMeshDisplay("LH_00", true);
                    pObj->setMeshDisplay("LH_01", false);
                } else {
                    pObj->setMeshDisplay("LH_00", false);
                    pObj->setMeshDisplay("LH_01", true);
                }
            }
            break;
        case OBJ_ID_EL26:
            if (cut >= 2) {
                pObj->setMeshDisplay("z_10", true);
                pObj->setMeshDisplay("z_05", false);
            }
            break;
        }
    }
}
