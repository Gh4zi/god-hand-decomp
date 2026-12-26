/* 98.8%, 5 registers at the end of case 2: 10 for m_WorkI[0] gets $v1 and m_Rno2 $v0, the game the other way round.
   Excluded: the order of the two statements, m_Rno2 += 1, m_Rno2 = 3 (one load less), m_WorkI[0] in front of SetMotion */
void cEm00::func_002557F8() {
    cVec from = *m_pPos;
    cVec to = *m_pPos;
    cVec ground;
    u16 flag;
    u32 motion;
    u32 seq;
    m_Flag |= 0x1000;
    switch (m_Rno2) {
    case 0:
        field_0x1710 = 0.0f;
        m_WorkVec[0].y = 0.234f;
        if (canGetWeapon()) {
            if (irand() & 1) {
                field_0x17c3 = 1;
            } else {
                field_0x17c3 = 0;
            }
        }
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            motion = m_pData[372] + (u32)m_pData;
            seq = m_pData[373] + (u32)m_pData;
            break;
        case OBJ_ID_EM56:
        case OBJ_ID_EM7E:
            motion = m_pData[2813] + (u32)m_pData;
            seq = m_pData[2814] + (u32)m_pData;
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            motion = m_pData[945] + (u32)m_pData;
            seq = m_pData[946] + (u32)m_pData;
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[673] + (u32)m_pData;
            seq = m_pData[674] + (u32)m_pData;
            break;
        case OBJ_ID_EM60:
            motion = m_pData[673] + (u32)m_pData;
            seq = m_pData[674] + (u32)m_pData;
            break;
        case OBJ_ID_EM64:
            motion = m_pData[3264] + (u32)m_pData;
            seq = m_pData[3265] + (u32)m_pData;
            break;
        case OBJ_ID_EM65:
            motion = m_pData[3590] + (u32)m_pData;
            seq = m_pData[3591] + (u32)m_pData;
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
        case OBJ_ID_EM41:
            motion = m_pData[1482] + (u32)m_pData;
            seq = m_pData[1483] + (u32)m_pData;
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            motion = m_pData[1482] + (u32)m_pData;
            seq = m_pData[1483] + (u32)m_pData;
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            motion = m_pData[1860] + (u32)m_pData;
            seq = m_pData[1861] + (u32)m_pData;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2894] + (u32)m_pData;
            seq = m_pData[2895] + (u32)m_pData;
            break;
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM25:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4D:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            motion = m_pData[1212] + (u32)m_pData;
            seq = m_pData[1213] + (u32)m_pData;
            break;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 4), *this, 0, 0, 0, 0);
        Snd.SeCall(SE_BLK_0, 0xF6, *this, 0, 0, 0, 0);
        m_MutekiTime = 10.0f;
        field_0x16e8 += 0x3E7;
        startAnger(0);
        m_WorkI[0] = 0;
        if (m_pDamageTake) {
            cGameObj *pHit = m_pDamageTake->m_pHitObj;
            if (pHit) {
                m_WorkI[0] = 10;
                m_WorkVec[1] = *pHit->m_pPos;
            }
        }
        m_Rot.y += (fRand1_1() * 0.5235988f);
        m_Rot.y = Adjust_theta(m_Rot.y);
        m_Rno2++;
    case 1:
        m_Flag |= 0x10000;
        m_pPos->y += m_WorkVec[0].y;
        m_WorkVec[0].y -= 0.026f;
        if (m_WorkVec[0].y <= 0.0f) {
            from.y += 0.5f;
            to.y = m_pPos->y - 10.0f;
            if (ChkLine(from, to, &ground, 0, 2, 0x400U, 0, 0, 0, 0, 0, 0, true) == 1) {
                if (m_pPos->y <= ground.y + 0.1f) {
                    m_pPos->y = ground.y;
                    m_Rno2 = 2;
                }
            }
        } else {
            cVec ceiling;
            to.y = m_pPos->y + 10.0f;
            if (ChkLine(from, to, &ceiling, 0, 7, 0, 0, 0, 0, 0, 0, 0, true) == 1) {
                f32 y = ceiling.y - 1.5f;
                if (y < m_pPos->y) {
                    m_pPos->y = y;
                    m_WorkVec[0].y = 0.0f;
                }
            }
        }
        field_0x434 |= 8;
        moveMotion(this);
        field_0x330.z = (m_MotionSpeed * -0.16f);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        setAreaBlow(4);
        break;
    case 2:
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            motion = m_pData[374] + (u32)m_pData;
            seq = m_pData[375] + (u32)m_pData;
            break;
        case OBJ_ID_EM56:
        case OBJ_ID_EM7E:
            motion = m_pData[2815] + (u32)m_pData;
            seq = m_pData[2816] + (u32)m_pData;
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            motion = m_pData[947] + (u32)m_pData;
            seq = m_pData[948] + (u32)m_pData;
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[675] + (u32)m_pData;
            seq = m_pData[676] + (u32)m_pData;
            break;
        case OBJ_ID_EM60:
            motion = m_pData[675] + (u32)m_pData;
            seq = m_pData[676] + (u32)m_pData;
            break;
        case OBJ_ID_EM64:
            motion = m_pData[3264] + (u32)m_pData;
            seq = m_pData[3265] + (u32)m_pData;
            break;
        case OBJ_ID_EM65:
            motion = m_pData[3590] + (u32)m_pData;
            seq = m_pData[3591] + (u32)m_pData;
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
        case OBJ_ID_EM41:
            motion = m_pData[1484] + (u32)m_pData;
            seq = m_pData[1485] + (u32)m_pData;
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            motion = m_pData[1484] + (u32)m_pData;
            seq = m_pData[1485] + (u32)m_pData;
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            motion = m_pData[374] + (u32)m_pData;
            seq = m_pData[375] + (u32)m_pData;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2894] + (u32)m_pData;
            seq = m_pData[2895] + (u32)m_pData;
            break;
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM25:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4D:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            motion = m_pData[1214] + (u32)m_pData;
            seq = m_pData[1215] + (u32)m_pData;
            break;
        }
        SetMotion(this, motion, seq, 0, 0.0f, flag, 0);
        SetEffectParts(eEffDataType_58, (eEffId) 2, this, 0, 0.0f, 0.0f, 0.0f, 1.0f, -1);
        m_Rno2++;
        m_WorkI[0] = 10;
    case 3:
        if (moveMotion(this)) {
            if (ckR700Area()) {
                return;
            }
            setNextAfterAttack();
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        if (m_WorkI[0]) {
            m_WorkI[0]--;
        } else {
            if (ckR700Area()) {
                return;
            }
            setNextAttack();
        }
        break;
    }
}
