#include <new>

#include "cEvent.h"
#include "cObj.h"
#include "cObjBaseArray.h"
#include "cOmBase.h"
#include "objId.h"
#include "types.h"

static void event7bQuit(int cut);

/* two things of the room are away in this event */
void event7bInit() {
    cOmBase *obj = objbaseArray.SearchOM("k03");
    if (obj) {
        obj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    obj = objbaseArray.SearchOM("tu06");
    if (obj) {
        obj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    Event.setExtraPlayQuit(event7bQuit);
}

static void event7bQuit(int cut) {
    cOmBase *obj = objbaseArray.SearchOM("k03");
    if (obj) {
        obj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
    obj = objbaseArray.SearchOM("tu06");
    if (obj) {
        obj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
    }
}
