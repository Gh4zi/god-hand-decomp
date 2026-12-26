/* 69%, 139 instructions for 138. leaveParent has the same first half and matches.
   Open: `this` gets $s1, needs $s0; behind it `no < partsNum` is calculated twice in the game (slt before and inside isInRange), once in ours;
   the address of `inv` (sp + 0x20) stays in a register in ours. Next: another shape of the test in front of getParts, a small function that gives the matrix of a part. */
void espBase::detach() {
    if (getParent()) {
        m_DetachFrame = 0;
        if (!(m_Flag & FLAG_DETACHED_POS)) {
            if (m_Flag & FLAG_DETACHED) {
                return;
            }
            m_Flag |= FLAG_DETACHED;
            cVec pos(m_Speed[0], m_Speed[1], m_Speed[2]);
            cMatrix mtx;
            MtxCopy(mtx, getParent()->getWorldMatrix());
            MtxSetTrans(mtx, cVec());
            sceVu0ApplyMatrix(pos, mtx, pos);
            m_Speed[0] = pos.x;
            m_Speed[1] = pos.y;
            m_Speed[2] = pos.z;
            if (field_0x141 == 1) {
                cVec speed(m_Accel[0], m_Accel[1], m_Accel[2]);
                sceVu0ApplyMatrix(speed, mtx, speed);
                m_Accel[0] = speed.x;
                m_Accel[1] = speed.y;
                m_Accel[2] = speed.z;
            }
        }
        cVec rot = getLocalRotation();
        if (getParent() && !(m_Flag & FLAG_KEEP_ROT)) {
            rot = getWorldRotation();
        }
        setLocalRotation(rot);
        cVec pos = getWorldTranslation();
        int no = m_pEst->m_PartsNo;
        if (no < m_pObj->getPartsNum()) {
            cParts *pParts = no == -2 ? m_pObj : m_pObj->getParts(no);
            cMatrix inv;
            sceVu0InversMatrix(inv, pParts->m_Mtx);
            sceVu0ApplyMatrix(pos, inv, pos);
            setLocalTranslation(pos);
        }
    }
}
