#include <new>

#include "cEvent.h"
#include "cObj.h"
#include "objId.h"
#include "types.h"

static void event4cMoveObj(cObj *pObj, u8 no, int cut, f32 frame);

void event4cInit() {
    Event.setExtraPlayMoveObj(event4cMoveObj);
}

/* which of their left hands two people have */
static void event4cMoveObj(cObj *pObj, u8 no, int cut, f32 frame) {
    if (pObj) {
        switch (pObj->m_Id) {
        case OBJ_ID_EL25:
            pObj->setMeshDisplay("LH_00", true);
            pObj->setMeshDisplay("LH_01", false);
            if (cut >= 6 && cut <= 8 && !(cut == 8 && frame >= 17.0f)) {
                pObj->setMeshDisplay("LH_00", false);
                pObj->setMeshDisplay("LH_01", true);
            }
            break;
        case OBJ_ID_EL27:
            pObj->setMeshDisplay("LH_00", true);
            pObj->setMeshDisplay("LH_01", false);
            if (cut >= 6 && cut <= 8 && !(cut == 8 && frame >= 17.0f)) {
                pObj->setMeshDisplay("LH_00", false);
                pObj->setMeshDisplay("LH_01", true);
            }
            break;
        }
    }
}
