/* Never compiled: it needs cOm5c::func_001AE700() (which of the three distances fits, 0 to 2, by 0x614) and a header for cOm5c. */
void cOm59::R1_strike() {
    u32 strike[] = { m_pData[4] + (u32)m_pData, m_pData[7] + (u32)m_pData, m_pData[10] + (u32)m_pData };
    u32 keep[] = { m_pData[5] + (u32)m_pData, m_pData[8] + (u32)m_pData, m_pData[11] + (u32)m_pData };
    u32 pull[] = { m_pData[6] + (u32)m_pData, m_pData[9] + (u32)m_pData, m_pData[12] + (u32)m_pData };
    u32 strikeSeq[] = { m_pData[17] + (u32)m_pData, m_pData[18] + (u32)m_pData, m_pData[19] + (u32)m_pData };
    u32 keepSeq[] = { m_pData[23] + (u32)m_pData, m_pData[24] + (u32)m_pData, m_pData[25] + (u32)m_pData };
    u32 pullSeq[] = { m_pData[20] + (u32)m_pData, m_pData[21] + (u32)m_pData, m_pData[22] + (u32)m_pData };
    int level = CoreSave.getGameLevel();
    level = level < 6 ? level : 5;
    int keepTime[LEVEL_NUM] = { 0, 70, 70, 40, 40, 10 };
    int readyTime[LEVEL_NUM] = { 0, 0, 3, 7, 7, 15 };
    switch (m_Rno2) {
    case 0:
        m_ArmFlag &= ~ARM_AGAIN;
        m_ReadyTime = readyTime[level];
        SetMotion(this, strike[m_Rno3], strikeSeq[m_Rno3], 10, 0.0f, 0, 0);
        m_Rno2++;
    case 1:
        if (--m_ReadyTime < 0) {
            m_ReadyTime = 0;
            m_ArmFlag |= ARM_READY;
        }
        if (field_0x3ac & 1) {
            if (m_pDamageGive) {
                m_pDamageGive->m_Damage = 40;
                m_pDamageGive->SetDamageCollFlashActive(m_GiveCollNo, true, 1);
            }
        }
        if (moveMotion(this)) {
            if (isKeepDown(level)) {
                m_Rno2 = 2;
                m_KeepTime = keepTime[level];
            } else if (isStrikeAgain(level)) {
                if (m_pParent) {
                    m_Rno3 = ((cOm5c *)m_pParent)->func_001AE700();
                }
                m_ArmFlag |= ARM_AGAIN;
                m_ArmFlag &= ~ARM_READY;
                m_ReadyTime = readyTime[level];
                SetMotion(this, strike[m_Rno3], strikeSeq[m_Rno3], 10, 0.0f, 0, 0);
            } else {
                m_pDamageTake->SetDamageCollActive(true);
                bitOn(m_pObjColl[m_Rno3]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
                SetMotion(this, pull[m_Rno3], pullSeq[m_Rno3], 10, 0.0f, 0, 0);
                m_Rno2 = 4;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_pDamageTake->SetDamageCollActive(true);
        bitOn(m_pObjColl[m_Rno3]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
        SetMotion(this, keep[m_Rno3], keepSeq[m_Rno3], 10, 0.0f, 0, 0);
        m_Rno2++;
    case 3:
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (--m_KeepTime < 0) {
            m_KeepTime = 0;
            SetMotion(this, pull[m_Rno3], pullSeq[m_Rno3], 10, 0.0f, 0, 0);
            m_Rno2++;
        }
        break;
    case 4:
        if (m_PullTime++ >= 61) {
            m_pDamageTake->SetDamageCollActive(false);
            bitOff(m_pObjColl[m_Rno3]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
        }
        if (moveMotion(this)) {
            m_PullTime = 0;
            m_pDamageTake->SetDamageCollActive(false);
            bitOff(m_pObjColl[m_Rno3]->m_Flag, cCollisionScrollSolid::FLAG_ACTIVE);
            m_Wait = 60;
            setRno(this, R0_WAIT, R1_STAY, 0, 0);
        }
        break;
    }
}
