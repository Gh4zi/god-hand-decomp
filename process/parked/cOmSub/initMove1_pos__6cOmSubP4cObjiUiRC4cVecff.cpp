/* initMove1_pos__6cOmSubP4cObjiUiRC4cVecff, 96.1% with the text below: getParts reads through $t1 (pParts), the game through $a1 (obj). cse takes the register whose last use is later, so obj must be used after pParts.
   Excluded: the ? :, parts < 0 first, a cObj * or cModel * in between, a helper for the second half with either order of its parameters. */

void cOmSub::initMove1_pos(cObj *obj, int parts, u32 time, const cVec &move, f32 begin, f32 end) {
    if (obj) {
        cParts *pParts = obj;
        if (parts >= 0) {
            cParts *p = obj->getParts(parts);
            pParts = p;
        }
        if (pParts) {
            m_pObj = obj;
            m_pParts = pParts;
            if (parts >= 0) {
                m_pPos = pParts->m_pLocalPos;
            } else {
                m_pPos = pParts->m_pPos;
            }
            m_BasePos = *m_pPos;
            m_BaseAng = pParts->m_Rot;
        }
    }
    setMove1_pos(time, move, begin, end);
}
