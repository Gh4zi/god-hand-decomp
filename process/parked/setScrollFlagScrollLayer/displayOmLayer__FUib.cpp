/* 38% (3 instructions missing). Stuck: the object is copied into a second register behind the test of the number ($a3 = $a2), 0x300 stays in a register, and both arms store on their own.
   Probably an inline function with the object as its parameter that shows or hides it. */
void displayOmLayer(u32 layer, bool on) {
    for (cObjBase **p = objbaseArray.begin(); p != objbaseArray.end(); p++) {
        if (!isIdIn((*p)->m_Id, OBJ_ID_OM, OBJ_ID_EF)) {
            continue;
        }
        cObjBase *pObj = *p;
        if (layer == pObj->field_0x2fd) {
            if (on) {
                pObj->m_ModelFlag &= ~2;
            } else {
                pObj->m_ModelFlag |= 2;
            }
        }
    }
}
