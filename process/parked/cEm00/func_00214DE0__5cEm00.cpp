/* 99.8%: the kind is loaded into $v0 behind the u16 of getMotionFlag(), the game has it in $v1 in front of it (0x90). It comes from m_WorkTime[1] = 1.0f between getMotionFlag() and the switch;
   0x254450 has the same three instructions, still open. Excluded: the store in front of the call, a local for the kind, int flag, start = 0.0f behind the call, 5 minutes of permute.py. */
void cEm00::func_00214DE0() {
    u32 motion;
    u32 seq;
    u16 flag;
    f32 start; /* where the motion begins */
    u8 isEnd;

    switch (m_Rno2) {
    case 0:
        dropBomb(0, 0);
        dropBomb(1, 0);
        if (field_0x6f0) {
            field_0x6f0->setActA0();
        }
        if (field_0x708) {
            field_0x708->setActB0();
        }
        start = 0.0f;
        flag = getMotionFlag();
        m_WorkTime[1] = 1.0f;
        switch (field_0x564) {
        default:
            motion = m_pData[59] + (u32)m_pData;
            seq = m_pData[60] + (u32)m_pData;
            m_WorkTime[1] = 0.6f;
            start = 5.0f;
            break;
        case OBJ_ID_EM13:
        case OBJ_ID_EM17:
            motion = m_pData[3015] + (u32)m_pData;
            seq = m_pData[3016] + (u32)m_pData;
            start = 8.0f;
            break;
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
            motion = m_pData[3455] + (u32)m_pData;
            seq = m_pData[3456] + (u32)m_pData;
            m_WorkTime[1] = 0.6f;
            start = 7.0f;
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
        case OBJ_ID_EM5A:
            motion = m_pData[1079] + (u32)m_pData;
            seq = m_pData[1080] + (u32)m_pData;
            start = 3.0f;
            break;
        case OBJ_ID_EM52:
            if (Rnd() & 1) {
            motion = m_pData[1079] + (u32)m_pData;
            seq = m_pData[1080] + (u32)m_pData;
                m_WorkTime[1] = 1.2f;
                start = 3.0f;
            } else {
            motion = m_pData[1085] + (u32)m_pData;
            seq = m_pData[1086] + (u32)m_pData;
                m_WorkTime[1] = 1.2f;
                start = 3.0f;
            }
            break;
        case OBJ_ID_EM56:
            if (irand() & 1) {
            motion = m_pData[2787] + (u32)m_pData;
            seq = m_pData[2788] + (u32)m_pData;
                if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                    seq = m_pData[2789] + (u32)m_pData;
                }
                setAttack(50, 0, 55, -1, 0);
                start = 1.0f;
            } else {
            motion = m_pData[2421] + (u32)m_pData;
            seq = m_pData[2422] + (u32)m_pData;
                start = 2.0f;
            }
            m_WorkTime[1] = 1.3f;
            break;
        case OBJ_ID_EM7E:
            if (irand() & 1) {
            motion = m_pData[2787] + (u32)m_pData;
            seq = m_pData[2789] + (u32)m_pData;
                setAttack(50, 0, 55, -1, 0);
                start = 1.0f;
            } else {
            motion = m_pData[2421] + (u32)m_pData;
            seq = m_pData[2422] + (u32)m_pData;
                start = 2.0f;
            }
            m_WorkTime[1] = 1.3f;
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
            motion = m_pData[834] + (u32)m_pData;
            seq = m_pData[835] + (u32)m_pData;
            start = 6.0f;
            break;
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
            motion = m_pData[2221] + (u32)m_pData;
            seq = m_pData[2222] + (u32)m_pData;
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
            motion = m_pData[539] + (u32)m_pData;
            seq = m_pData[540] + (u32)m_pData;
            m_WorkTime[1] = 1.5f;
            break;
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[2049] + (u32)m_pData;
            seq = m_pData[2050] + (u32)m_pData;
            start = 5.0f;
            if (field_0x564 == OBJ_ID_EM79) {
                dropWeapon();
            }
            break;
        case OBJ_ID_EM0C:
        case OBJ_ID_EM4F:
            motion = m_pData[1967] + (u32)m_pData;
            seq = m_pData[1968] + (u32)m_pData;
            m_WorkTime[1] = 1.5f;
            start = 7.0f;
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
        case OBJ_ID_EM41:
            motion = m_pData[1385] + (u32)m_pData;
            seq = m_pData[1386] + (u32)m_pData;
            start = 4.0f;
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            motion = m_pData[1385] + (u32)m_pData;
            seq = m_pData[1386] + (u32)m_pData;
            start = 4.0f;
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            motion = m_pData[1619] + (u32)m_pData;
            seq = m_pData[1620] + (u32)m_pData;
            start = 7.0f;
            break;
        case OBJ_ID_EM60:
            motion = m_pData[3102] + (u32)m_pData;
            seq = m_pData[3103] + (u32)m_pData;
            start = 7.0f;
            break;
        case OBJ_ID_EM64:
            motion = m_pData[3227] + (u32)m_pData;
            seq = m_pData[3228] + (u32)m_pData;
            break;
        case OBJ_ID_EM65:
            motion = m_pData[3529] + (u32)m_pData;
            seq = m_pData[3530] + (u32)m_pData;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2907] + (u32)m_pData;
            seq = m_pData[2908] + (u32)m_pData;
            m_WorkTime[1] = 1.5f;
            start = 7.0f;
            break;
        }
        if (m_Rno3) {
            m_WorkTime[0] = start;
            start = 0.0f;
            if (m_WorkTime[0] <= 0.0f) {
                m_MutekiTime = 15.0f;
            }
        } else {
            m_WorkTime[0] = 0.0f;
            m_MutekiTime = 15.0f;
        }
        SetMotion(this, motion, seq, 3, start, flag | 0x40, 0);
        field_0x16e0 = 0;
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        if (m_WorkTime[0] > 0.0f) {
            m_WorkTime[0] -= m_MotionSpeed;
            if (m_WorkTime[0] <= 0.0f) {
                m_MutekiTime = 15.0f;
            }
        }
        isEnd = 0;
        if (moveMotion(this)) {
            isEnd = 1;
        }
        if (!isDizzy() && (field_0x3ac & SEQ_NEXT)) {
            isEnd = 1;
        }
        if (isEnd) {
            switch (field_0x564) {
            case OBJ_ID_EM00:
            case OBJ_ID_EM01:
            case OBJ_ID_EM02:
            case OBJ_ID_EM03:
            case OBJ_ID_EM04:
            case OBJ_ID_EM16:
            case OBJ_ID_EM27:
            case OBJ_ID_EM28:
            case OBJ_ID_EM29:
            case OBJ_ID_EM2A:
            case OBJ_ID_EM2B:
            case OBJ_ID_EM3A:
            case OBJ_ID_EM3B:
            case OBJ_ID_EM40:
            case OBJ_ID_EM42:
            case OBJ_ID_EM43:
            case OBJ_ID_EM44:
            case OBJ_ID_EM4A:
            case OBJ_ID_EM4B:
            case OBJ_ID_EM5B:
                if (field_0x564 == OBJ_ID_EM28 && m_TgtDistSq > 12.25f) {
                    if (m_Flag2 & 8) {
                        setRno(this, 0, 16, 0, 0);
                    } else {
                        setRno(this, 0, 15, 0, 0);
                    }
                    break;
                }
                if (irand() & 1) {
                    setRno(this, 0, 22, 0, 0);
                } else {
                    setNextAttack();
                }
                break;
            case OBJ_ID_EM75:
            case OBJ_ID_EM76:
                if ((m_Flag2 & 0x10000) || ((m_Flag2 & 0x80) && (irand() & 1))) {
                    setRno(this, 0, 138, 0, 0);
                    return;
                }
                if ((m_Flag2 & 0x100) && field_0x1869 > 0 && m_TgtDistSq > 9.0f) {
                    setRno(this, 0, 57, 0, 0);
                    return;
                }
                if (!(m_Flag2 & 0x380) && m_TgtDistSq > 9.0f && field_0x17a8 > 50) {
                    setRno(this, 0, 58, 0, 0);
                    return;
                }
                if (!(m_Flag2 & 0x10380) && (irand() & 1)) {
                    setRno(this, 0, 22, 0, 0);
                } else {
                    setNextAttack();
                }
                break;
            case OBJ_ID_EM05:
            case OBJ_ID_EM07:
            case OBJ_ID_EM24:
            case OBJ_ID_EM41:
                if (m_TgtDistSq < 9.0f && (irand() & 1) && setGotoPlayerSide(6.0f)) {
                    return;
                }
                if (m_TgtDistSq > 12.25f && !g_EmManage.CkWait541()) {
                    g_EmManage.m_Wait541 = 90;
                    switch (irand() & 1) {
                    case 0:
                    default:
                        setRno(this, 0, 12, 0, 0);
                        break;
                    case 1:
                        setRno(this, 0, 17, 0, 0);
                        break;
                    }
                }
                if (m_TgtDistSq < 6.25f && (irand() & 1)) {
                    setRno(this, 0, 22, 0, 0);
                } else if (irand() & 1) {
                    m_AttackWait = 0;
                    field_0x16e0 = 0;
                    if (setNextAttack() == 0) {
                        setNextAfterAttack();
                    }
                } else {
                    setRno(this, 0, 10, 0, 1);
                }
                break;
            case OBJ_ID_EM08:
                if (m_TgtDistSq < 9.0f && field_0x16e4 <= 0.0f && (irand() & 3) == 0) {
                    setRno(this, 0, 45, 0, 0);
                    field_0x16e4 = 300.0f;
                    return;
                }
                if (m_TgtDistSq < 9.0f && (irand() & 1) && setGotoPlayerSide(6.0f)) {
                    return;
                }
                if (m_TgtDistSq > 9.0f && field_0x700 && !field_0x700->isBoomerang()) {
                    setRno(this, 0, 14, 0, 0);
                } else if (m_TgtDistSq < 6.25f && (irand() & 1) && field_0x700 && !field_0x700->isBoomerang()) {
                    setRno(this, 0, 22, 0, 0);
                } else if (irand() & 1) {
                    m_AttackWait = 0;
                    field_0x16e0 = 0;
                    if (setNextAttack() == 0) {
                        setNextAfterAttack();
                    }
                } else {
                    setRno(this, 0, 10, 0, 1);
                }
                break;
            case OBJ_ID_EM1F:
                if (field_0x16e4 <= 0.0f && m_TgtDistSq > 9.0f && (u32)g_EmManage.getKindEmNum(m_Id, field_0x564) < 2) {
                    setRno(this, 0, 139, 0, 0);
                    return;
                }
            case OBJ_ID_EM09:
                if (m_TgtDistSq < 25.0f && (irand() & 1)) {
                    setRno(this, 0, 22, 0, 0);
                    break;
                }
                if ((irand() & 1) == 0) {
                    setRno(this, 0, 10, 0, 1);
                    break;
                }
                m_AttackWait = 0;
                field_0x16e0 = 0;
                if (setNextAttack()) {
                    break;
                }
            default:
                setNextAfterAttack();
                break;
            case OBJ_ID_EM14:
            case OBJ_ID_EM15:
                if (g_EmManage.CkWaitTime()) {
                    if (m_TgtDistSq < 9.0f) {
                        setRno(this, 0, 10, 0, 1);
                        return;
                    }
                    if (m_TgtDistSq < 36.0f) {
                        setRno(this, 0, 23, 0, 1);
                        return;
                    }
                }
                if (irand() & 1) {
                    setRno(this, 0, 22, 0, 0);
                } else {
                    setNextAttack();
                }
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
            case OBJ_ID_EM48:
            case OBJ_ID_EM49:
            case OBJ_ID_EM4C:
            case OBJ_ID_EM4D:
            case OBJ_ID_EM4E:
            case OBJ_ID_EM52:
                if (irand() & 1) {
                    if (field_0x6f0) {
                        if (m_TgtDistSq < 16.0f) {
                            setRno(this, 0, 22, 0, 0);
                            break;
                        }
                    } else if (m_TgtDistSq < 6.25f) {
                        setRno(this, 0, 22, 0, 0);
                        break;
                    }
                }
                if (m_TgtDistSq < 6.25f && (irand() & 1)) {
                    setRno(this, 0, 10, 0, 1);
                } else {
                    setNextAttack();
                }
                break;
            case OBJ_ID_EM2F:
                if (m_TgtDistSq > 9.0f && field_0x700 && !field_0x700->isBoomerang()) {
                    setRno(this, 0, 14, 0, 0);
                    break;
                }
                if (irand() & 1) {
                    if (field_0x6f0) {
                        if (m_TgtDistSq < 16.0f) {
                            setRno(this, 0, 22, 0, 0);
                            break;
                        }
                    } else {
                        if (m_TgtDistSq < 6.25f) {
                            setRno(this, 0, 22, 0, 0);
                            break;
                        }
                    }
                }
                if (m_TgtDistSq < 6.25f && (irand() & 1)) {
                    setRno(this, 0, 10, 0, 1);
                } else {
                    setNextAttack();
                }
                break;
            case OBJ_ID_EM0B:
                switch (irand() % 3) {
                case 0:
                default:
                    setRno(this, 0, 31, 0, 0);
                    break;
                case 1:
                    setRno(this, 0, 27, 0, 0);
                    break;
                case 2:
                    if (m_TgtDistSq < 6.25f) {
                        setRno(this, 0, 22, 0, 0);
                    } else {
                        setRno(this, 0, 31, 0, 0);
                    }
                    break;
                }
                return;
            case OBJ_ID_EM56:
            case OBJ_ID_EM7E:
                if (m_TgtDistSq > 25.0f && Sys.m_RoomNo == 0x406 && (irand() & 3) == 0) {
                    setRno(this, 0, 107, 0, 0);
                    return;
                }
                if (m_TgtDistSq < 4.0f) {
                    setRno(this, 0, 22, 0, 0);
                    return;
                }
                if (m_TgtDistSq < 25.0f) {
                    if (field_0x564 == OBJ_ID_EM7E && (irand() & 1)) {
                        setRno(this, 0, 17, 0, 0);
                    } else {
                        setRno(this, 0, 23, 0, 0);
                    }
                    return;
                }
                break;
            case OBJ_ID_EM78:
                if (Sys.m_RoomNo == 0x303 && m_TgtDistSq > 9.0f && m_Hp < m_HpMax / 2 && field_0x1728 <= 0.0f) {
                    setRno(this, 0, 140, 0, 0);
                    return;
                }
                break;
            case OBJ_ID_EM13:
            case OBJ_ID_EM17:
                if (m_TgtDistSq > 9.0f && !g_EmManage.CkWait541()) {
                    g_EmManage.m_Wait541 = (s8)150;
                    setRno(this, 0, 73, 0, 0);
                    return;
                }
                break;
            case OBJ_ID_EM50:
                if (m_TgtDistSq > 9.0f) {
                    if (irand() & 1) {
                        setRno(this, 0, 32, 0, 0);
                    } else {
                        setRno(this, 0, 25, 0, 0);
                    }
                    return;
                }
                break;
            case OBJ_ID_EM51:
                if (m_TgtDistSq > 9.0f) {
                    switch (irand() % 3) {
                    case 0:
                    default:
                        setRno(this, 0, 32, 0, 0);
                        break;
                    case 1:
                        setRno(this, 0, 25, 0, 0);
                        break;
                    case 2:
                        setRno(this, 0, 35, 0, 1);
                        break;
                    }
                    return;
                }
                break;
            case OBJ_ID_EM60:
                switch (irand() & 3) {
                case 0:
                default:
                    setRno(this, 0, 22, 0, 0);
                    break;
                case 1:
                    setRno(this, 0, 35, 0, 0);
                    break;
                case 2:
                    setRno(this, 0, 26, 0, 0);
                    break;
                case 3:
                    setRno(this, 0, 34, 0, 0);
                    break;
                }
                return;
            }
            setNextAfterAttack();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(m_WorkTime[1]);
        break;
    }
    switch (field_0x564) {
    case OBJ_ID_EM0F:
        if (field_0x1714 <= 0.0f && (field_0x3ac & SEQ_BLOW1)) {
            createBomb(0);
            dropBomb(0, 0);
        }
        break;
    case OBJ_ID_EM56:
    case OBJ_ID_EM7E:
        moveAttack();
        break;
    }
}
