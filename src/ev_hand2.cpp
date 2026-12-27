#include <new>

#include "cEvent.h"
#include "cObj.h"
#include "objId.h"
#include "types.h"

static void event03MoveObj(cObj *pObj, u8 no, int cut, f32 frame);

void event03Init() {
    Event.setExtraPlayMoveObj(event03MoveObj);
}

/* which of their right hands two people have */
static void event03MoveObj(cObj *pObj, u8 no, int cut, f32 frame) {
    if (pObj) {
        switch (pObj->m_Id) {
        case OBJ_ID_EL05:
            if (cut >= 18) {
                pObj->setMeshDisplay("RH_00", false);
                pObj->setMeshDisplay("RH_01", true);
            }
            break;
        case OBJ_ID_EL07:
            if (cut >= 18) {
                pObj->setMeshDisplay("RH_00", false);
            }
            break;
        }
    }
}
