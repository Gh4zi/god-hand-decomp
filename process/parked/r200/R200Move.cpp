/* r200 0x338 R200Move, 96.6%, 117 of 117 instructions: only the registers of the constants 3 (needs $s4) and -2 (needs $s5) are exchanged:
   the game takes the 3 of setRno out of the loop before the -2 of bitOff.
   Excluded: the four m_Rno written out (the pointer is loaded again), a local for the object, two ifs, bitOff with a pointer, &= (a word, not -2), bool or u8 in roomFlagCk.
   Next: a function of the class cOmbd or of cR200catapult that sets the state 3 and stands in front of the rest (the constant is then the older one).
   move() stands in cR200catapult in front of isActive(): only so isActive is called. */
class cR200catapult { ...
    void move() {
        if (isActive() == 1) {
            if (!flagTest(m_pObj->m_OmFlag, cOmBase::OM_FLAG_ACTIVE)) {
                if (roomFlagCk(m_OnFlag)) {
                    bitOn(m_pObj->m_OmFlag, cOmBase::OM_FLAG_ACTIVE);
                    roomFlagOff(m_OnFlag);
                }
            } else if (roomFlagCk(m_OffFlag) && m_pObj->m_Rno1 < cOmbd::MOVE_FLY) {
                bitOff(m_pObj->m_OmFlag, cOmBase::OM_FLAG_ACTIVE);
                roomFlagOff(m_OffFlag);
                setRno(m_pObj, 3, 0, 0, 0);
                m_pObj = 0;
            }
        }
    }
};

void R200Move() {
    for (int i = 0; i < cR200::CATAPULT_NUM; i++) {
        Room()->m_Catapult[i].move();
    }
}


/* in front of the class */
/* GUESS: the names of these two */
inline bool roomFlagCk(int no) {
    if (no < cSceAtManager::FLAG_NUM) {
        return bitCkTop(&Sys.m_Flag5ec, no);
    }
    return 0;
}
inline void roomFlagOff(int no) {
    if (no < cSceAtManager::FLAG_NUM) {
        bitOffTop(&Sys.m_Flag5ec, no);
    }
}

