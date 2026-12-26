/* setStartPos__6cOmSub, 74% (300 of 306) with movePosTo written out in the function, 76% with (m_Flag & x) == 0 and a reference to the place (forms below).
   The compiler removes the test for the same address in "move = a - b" and "ang = rot + move"; the game keeps it for move (0x0 and 0x30) and ang (0x60), not for ofs (0x90).
   It stays when the address is a register that is not known as frame + number. The frame says: position 0x30 bytes, then one block of 0x90 for the angles, so moveAngTo is an inline function with addAng in it;
   in move1 the second move lies on the place of the first one.
   Right already: isGameObj with a result that starts at 0; "if ((m_Flag & FLAG_KEEP_ANG) == 0)" for bnez; "cVec &pos = *pObj->m_pPos; pos = pos + move;" in addPos.
   Excluded: early returns, && of both tests, by value, a difference returned by a function, both vectors at the top, one function around both.
   Next: why the constant 1 of the test of isGameObj leaves the first loop ($s6) in the game; what stands between the start of the inline function and move. */

/* The inline functions of the class, for all files of this folder; cOmSub.h needs capVu0.h, cGameObj.h, mtx.h and objId.h for them.
    ( GUESS: the names of these )
    void setObj(cObj *obj, int parts) {
        if (obj) {
            cParts *pParts = parts >= 0 ? obj->getParts(parts) : obj;
            if (pParts) {
                m_pObj = obj;
                m_pParts = pParts;
                m_pPos = parts >= 0 ? pParts->m_pLocalPos : pParts->m_pPos;
                m_BasePos = *m_pPos;
                m_BaseAng = pParts->m_Rot;
            }
        }
    }
    static int isGameObj(cObj *obj) {
        int id = obj->m_Id;
        int result = 0;
        if (isIdInRange(id, OBJ_ID_PL, OBJ_ID_EM - 1) || isIdInRange(id, OBJ_ID_EM, OBJ_ID_OM) || isIdInRange(id, OBJ_ID_OM, OBJ_ID_EF) ||
            isIdInRange(id, OBJ_ID_EF, OBJ_ID_EL)) {
            result = 1;
        }
        return result;
    }
    void addPos(const cVec &move) {
        if (!(m_Flag & FLAG_KEEP_POS)) {
            if (m_pParts) {
                *m_pPos = *m_pPos + move;
                for (u32 i = 0; i < 8; i++) {
                    if (m_pChild[i]) {
                        *m_pChild[i]->m_pPos = *m_pChild[i]->m_pPos + move;
                        if (isGameObj(m_pChild[i]) == 1) {
                            ((cGameObj *)m_pChild[i])->setPos(*m_pChild[i]->m_pPos);
                        }
                    }
                }
            }
        }
    }
    void addAng(const cVec &move) {
        if (!(m_Flag & FLAG_KEEP_ANG)) {
            if (m_pParts) {
                cVec ang;
                cVec rot;
                rot = m_pParts->m_Rot;
                ang = rot + move;
                Adjust_theta_vec(ang);
                m_pParts->m_Rot = ang;
                m_pObj->calcParts();
                cVec trans;
                MtxGetTrans(trans, m_pParts->m_Mtx);
                for (u32 i = 0; i < 8; i++) {
                    cObj *pChild = m_pChild[i];
                    if (pChild) {
                        cVec ofs;
                        ofs = *pChild->m_pPos - trans;
                        *pChild->m_pPos = m_pParts->m_Mtx * ofs;
                        if (isGameObj(m_pChild[i]) == 1) {
                            ((cGameObj *)m_pChild[i])->setPos(*m_pChild[i]->m_pPos);
                        }
                    }
                }
            }
        }
    }
    void movePosTo(const cVec &pos) {
        if (m_pParts) {
            cVec move;
            move = pos - *m_pPos;
            addPos(move);
        }
    }
    void moveAngTo(const cVec &ang) {
        if (m_pParts) {
            cVec move;
            move = ang - m_pParts->m_Rot;
            addAng(move);
        }
    }

*/

void cOmSub::setStartPos() {
    movePosTo(m_StartPos);
    moveAngTo(m_StartAng);
}

#if 0 /* the 76% form with free functions */
inline void addP(cOmSub *p, const cVec &move) {
if ((p->m_Flag & 2) == 0) {
if (p->m_pParts) {
cVec &pos = *p->m_pPos;
    pos = pos + move;
    for (u32 i = 0; i < 8; i++) {
        if (p->m_pChild[i]) {
            cVec &childPos = *p->m_pChild[i]->m_pPos;
            childPos = childPos + move;
            if (cOmSub::isGameObj(p->m_pChild[i]) == 1) {
                ((cGameObj *)p->m_pChild[i])->setPos(*p->m_pChild[i]->m_pPos);
            }
        }
    }
}
}
}
inline void addA(cOmSub *p, const cVec &move) {
if ((p->m_Flag & 1) == 0) {
if (p->m_pParts) {
cVec ang;
    cVec rot;
    rot = p->m_pParts->m_Rot;
    ang = rot + move;
    Adjust_theta_vec(ang);
    p->m_pParts->m_Rot = ang;
    p->m_pObj->calcParts();
    cVec trans;
    MtxGetTrans(trans, p->m_pParts->m_Mtx);
    for (u32 i = 0; i < 8; i++) {
        cObj *pChild = p->m_pChild[i];
        if (pChild) {
            cVec ofs;
            ofs = *pChild->m_pPos - trans;
            *pChild->m_pPos = p->m_pParts->m_Mtx * ofs;
            if (cOmSub::isGameObj(p->m_pChild[i]) == 1) {
                ((cGameObj *)p->m_pChild[i])->setPos(*p->m_pChild[i]->m_pPos);
            }
        }
    }
}
}
}
inline void toP(cOmSub *p, const cVec &pos) { if (p->m_pParts) { cVec move; move = pos - *p->m_pPos; addP(p, move); } }
inline void toA(cOmSub *p, const cVec &ang) { if (p->m_pParts) { cVec move; move = ang - p->m_pParts->m_Rot; addA(p, move); } }
inline void to(cOmSub *p, const cVec &ang) { toA(p, ang); }
void cOmSub::setStartPos() {
if (m_pParts) { cVec move; move = m_StartPos - *m_pPos; addP(this, move); }
to(this, m_StartAng);
}
#endif
