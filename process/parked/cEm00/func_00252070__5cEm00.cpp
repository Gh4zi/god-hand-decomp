/* 99.5%, 5 registers: at 'm_Flag |= 0x20000; m_Flag |= 0x10000; *m_pPos += m_WorkVec[2]' the constant 0x10000 gets $a0 and m_pPos $a1, the game the other way round.
   Excluded: the order of the two flags, m_MutekiTime in front, between and behind. Next: an inline for the speed, or a local pointer to the place. m_WorkVec needs a third element (0x5E0, now m_WorkF) 
   Also excluded: all 24 orders of the four statements, a local pointer, inline functions, m_WorkF as a cVec, permute.py (5 minutes). Calculated: both get their register in local-alloc, the constant has 2 uses over 10 instructions, m_pPos 2 uses over 12; the game needs m_pPos first: a third use of it, or the constant alive longer. Also excluded: bitOn(), a pointer, a reference, operator+= by name, with all orders.
   Next: a return type (SetEffectParts returned int, that solved 0x2557f8). */
void cEm00::func_00252070() {
    u16 flag;
    u32 motion;
    u32 seq;

    m_Flag |= 0x21020;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        field_0x1710 = 0.0f;
        if (m_pDamageTake) {
            cGameObj *pHit = m_pDamageTake->m_pHitObj;
            m_Rno3 = 0;
            if (pHit) {
                f32 ang = Turn_dest(*m_pPos, m_Rot.y, *pHit->m_pPos, PI);
                ang = absF(ang);
                if (pHit == Getplayer()) {
                    m_Rot.y = Adjust_theta(Getplayer()->m_Rot.y + PI);
                } else {
                    SetTgtTurn(*pHit->m_pPos, PI);
                }
                if (ang > PI / 2.0f) {
                    m_Rno3 = 1;
                    m_Rot.y = Adjust_theta(m_Rot.y + PI);
                }
            }
        }
        flag = getMotionFlag();
        switch (field_0x564) {
        case OBJ_ID_EM7E:
        default:
            switch (irand() % 5) {
            case 0:
            default:
                motion = m_pData[196] + (u32)m_pData;
                seq = m_pData[197] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[198] + (u32)m_pData;
                seq = m_pData[199] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[200] + (u32)m_pData;
                seq = m_pData[201] + (u32)m_pData;
                break;
            case 3:
                motion = m_pData[202] + (u32)m_pData;
                seq = m_pData[203] + (u32)m_pData;
                break;
            case 4:
                motion = m_pData[204] + (u32)m_pData;
                seq = m_pData[205] + (u32)m_pData;
                break;
            }
            break;
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
            switch (irand() % 3) {
            default:
            case 0:
                motion = m_pData[1754] + (u32)m_pData;
                seq = m_pData[1755] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[1756] + (u32)m_pData;
                seq = m_pData[1757] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[1758] + (u32)m_pData;
                seq = m_pData[1759] + (u32)m_pData;
                break;
            }
            break;
        case OBJ_ID_EM56:
            switch (irand() % 3) {
            default:
            case 0:
                motion = m_pData[2817] + (u32)m_pData;
                seq = m_pData[2818] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[2819] + (u32)m_pData;
                seq = m_pData[2820] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[2821] + (u32)m_pData;
                seq = m_pData[2822] + (u32)m_pData;
                break;
            }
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
            switch (irand() % 5) {
            case 0:
            default:
                motion = m_pData[949] + (u32)m_pData;
                seq = m_pData[950] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[951] + (u32)m_pData;
                seq = m_pData[952] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[953] + (u32)m_pData;
                seq = m_pData[954] + (u32)m_pData;
                break;
            case 3:
                motion = m_pData[955] + (u32)m_pData;
                seq = m_pData[956] + (u32)m_pData;
                break;
            case 4:
                motion = m_pData[957] + (u32)m_pData;
                seq = m_pData[958] + (u32)m_pData;
                break;
            }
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
            switch (irand() % 5) {
            case 0:
            default:
                motion = m_pData[677] + (u32)m_pData;
                seq = m_pData[678] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[679] + (u32)m_pData;
                seq = m_pData[680] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[681] + (u32)m_pData;
                seq = m_pData[682] + (u32)m_pData;
                break;
            case 3:
                motion = m_pData[683] + (u32)m_pData;
                seq = m_pData[684] + (u32)m_pData;
                break;
            case 4:
                motion = m_pData[685] + (u32)m_pData;
                seq = m_pData[686] + (u32)m_pData;
                break;
            }
            break;
        case OBJ_ID_EM60:
            switch (irand() % 3) {
            default:
            case 0:
                motion = m_pData[3171] + (u32)m_pData;
                seq = m_pData[3172] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[3173] + (u32)m_pData;
                seq = m_pData[3174] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[3173] + (u32)m_pData;
                seq = m_pData[3176] + (u32)m_pData;
                break;
            }
            break;
        case OBJ_ID_EM64:
            switch (irand() % 3) {
            default:
            case 0:
                motion = m_pData[3290] + (u32)m_pData;
                seq = m_pData[3291] + (u32)m_pData;
                if (m_pEm63) {
                    m_pEm63->setMove_09(0);
                }
                break;
            case 1:
                motion = m_pData[3292] + (u32)m_pData;
                seq = m_pData[3293] + (u32)m_pData;
                if (m_pEm63) {
                    m_pEm63->setMove_09(1);
                }
                break;
            case 2:
                motion = m_pData[3294] + (u32)m_pData;
                seq = m_pData[3295] + (u32)m_pData;
                if (m_pEm63) {
                    m_pEm63->setMove_09(2);
                }
                break;
            }
            break;
        case OBJ_ID_EM65:
            if (m_Flag2 & 0x20000000) {
                switch (irand() & 1) {
                default:
                case 0:
                    motion = m_pData[3556] + (u32)m_pData;
                    seq = m_pData[3557] + (u32)m_pData;
                    break;
                case 1:
                    motion = m_pData[3558] + (u32)m_pData;
                    seq = m_pData[3559] + (u32)m_pData;
                    break;
                }
                break;
            }
            if (irand() & 1) {
                motion = m_pData[3552] + (u32)m_pData;
                seq = m_pData[3553] + (u32)m_pData;
                if (m_pEm66) {
                    m_pEm66->setMotion(0x30);
                }
            } else {
                motion = m_pData[3554] + (u32)m_pData;
                seq = m_pData[3555] + (u32)m_pData;
                if (m_pEm66) {
                    m_pEm66->setMotion(0x31);
                }
            }
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
        case OBJ_ID_EM41:
            switch (irand() % 3) {
            default:
            case 0:
                motion = m_pData[1486] + (u32)m_pData;
                seq = m_pData[1487] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[1488] + (u32)m_pData;
                seq = m_pData[1489] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[1490] + (u32)m_pData;
                seq = m_pData[1491] + (u32)m_pData;
                break;
            }
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM1F:
            switch (irand() % 3) {
            default:
            case 0:
                motion = m_pData[1486] + (u32)m_pData;
                seq = m_pData[1487] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[1488] + (u32)m_pData;
                seq = m_pData[1489] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[1490] + (u32)m_pData;
                seq = m_pData[1491] + (u32)m_pData;
                break;
            }
            break;
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            switch (irand() % 5) {
            case 0:
            default:
                motion = m_pData[1862] + (u32)m_pData;
                seq = m_pData[1863] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[1864] + (u32)m_pData;
                seq = m_pData[1865] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[1866] + (u32)m_pData;
                seq = m_pData[1867] + (u32)m_pData;
                break;
            case 3:
                motion = m_pData[1868] + (u32)m_pData;
                seq = m_pData[1869] + (u32)m_pData;
                break;
            case 4:
                motion = m_pData[1870] + (u32)m_pData;
                seq = m_pData[1871] + (u32)m_pData;
                break;
            }
            break;
        case OBJ_ID_EM23:
            switch (irand() % 5) {
            case 0:
            default:
                motion = m_pData[2991] + (u32)m_pData;
                seq = m_pData[2992] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[2991] + (u32)m_pData;
                seq = m_pData[2992] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[2991] + (u32)m_pData;
                seq = m_pData[2992] + (u32)m_pData;
                break;
            case 3:
                motion = m_pData[2991] + (u32)m_pData;
                seq = m_pData[2992] + (u32)m_pData;
                break;
            case 4:
                motion = m_pData[2991] + (u32)m_pData;
                seq = m_pData[2992] + (u32)m_pData;
                break;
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
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4D:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            switch (irand() % 5) {
            case 0:
            default:
                motion = m_pData[1216] + (u32)m_pData;
                seq = m_pData[1217] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[1218] + (u32)m_pData;
                seq = m_pData[1219] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[1220] + (u32)m_pData;
                seq = m_pData[1221] + (u32)m_pData;
                break;
            case 3:
                motion = m_pData[1222] + (u32)m_pData;
                seq = m_pData[1223] + (u32)m_pData;
                break;
            case 4:
                motion = m_pData[1224] + (u32)m_pData;
                seq = m_pData[1225] + (u32)m_pData;
                break;
            }
            break;
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
            switch (irand() % 3) {
            default:
            case 0:
                motion = m_pData[2288] + (u32)m_pData;
                seq = m_pData[2289] + (u32)m_pData;
                break;
            case 1:
                motion = m_pData[2290] + (u32)m_pData;
                seq = m_pData[2291] + (u32)m_pData;
                break;
            case 2:
                motion = m_pData[2292] + (u32)m_pData;
                seq = m_pData[2293] + (u32)m_pData;
                break;
            }
            break;
        }
        SetMotion(this, motion, seq, 5, 0.0f, flag, 0);
        if (m_Rno3 == 0) {
            m_WorkVec[0].x = 0.0f;
            m_WorkVec[0].y = 0.0f;
            m_WorkVec[0].z = -1.5f;
            m_WorkVec[0].w = 1.0f;
        } else {
            m_WorkVec[0].x = 0.0f;
            m_WorkVec[0].y = 0.0f;
            m_WorkVec[0].z = 1.5f;
            m_WorkVec[0].w = 1.0f;
        }
        m_WorkI[1] = 0;
        m_WorkVec[0].y = 0.75f;
        m_WorkI[0] = 40;
        Snd.SeCall(SE_BLK_EM, (s16)(GetSeqSEBase(this) + 12), *this, 0, 0, 0, 0);
        switch (field_0x564) {
        default:
            Snd.SeCall(SE_BLK_0, 0x2B, *this, 0, 0, 0, 0);
            Snd.SeCall(SE_BLK_0, 0x2E, *this, 0, 0, 0, 0);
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
            Snd.SeCall(SE_BLK_EM, 0x1E, *this, 0, 0, 0, 0);
            break;
        }
        SetMotionEffect(this, eEffDataType_58, (eEffId)8, 0, eEspEraseMode_2, 0);
        m_WorkVec[1] = *m_pPos;
        if (m_Hp <= 0 && !(m_Flag2 & FLAG2_NO_LOST)) {
            dropItem();
            if (field_0x564 != OBJ_ID_EM1F || !(m_Flag2 & 0x100000)) {
                func_00273630();
                if (checkDeadFlag() == 0 && m_DeadFlagNo != 0xFF) {
                    CoreSave.addKillEmNum();
                    setDeadFlag();
                }
            }
        }
        m_Rno2++;
    case 1:
        m_Flag |= 0x10000;
        moveMotion(this);
        field_0x330 = m_WorkVec[0] * m_MotionSpeed;
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (--m_WorkI[0] <= 0) {
            cVec pos;
            pos = *m_pPos;
            pos.y += 1.0f;
            SetEffectPos(eEffDataType_58, (eEffId)9, 0, pos, 1.0f, -1);
            m_Color.w = 0.0f;
            Snd.SeCall(SE_BLK_0, 0x2C, *this, 0, 0, 0, 0);
            Snd.SeCall(SE_BLK_0, 0x35, *this, 0, 0, 0, 0);
            Snd.SeCall(SE_BLK_0, 0xDA, *this, 0, 0, 0, 0);
            if ((m_Set.m_Flag & SET_FLAG_DEVIL_EVENT) || m_Hp > 0 || (m_Flag2 & FLAG2_NO_LOST)) {
                m_Rno2++;
                break;
            }
            setRno(this, 2, 2, 0, 1);
        }
        {
            cVec from;
            cVec to;
            cVec hit;
            from = m_PosOld;
            to = *m_pPos;
            from.y += 1.0f;
            to.y += 1.0f;
            if (ChkLine(from, to, &hit, 0, 7, 0x1A4, 0, 0, 0, 0, 0, 0, true) == 1) {
                SetEffectPos((eEffDataType)0, (eEffId)16, 0, hit, 1.0f, -1);
            }

        }
        m_MutekiTime = 3.0f;
        setAreaBlow(1);
        break;
    case 2:
        m_WorkTime[0] = 30.0f;
        m_WorkVec[2] = m_WorkVec[1] - *m_pPos;
        m_WorkVec[2] *= 1.0f / m_WorkTime[0];
        m_Rno2++;
    case 3:
        m_Flag |= 0x20000;
        m_Flag |= 0x10000;
        m_MutekiTime = 3.0f;
        *m_pPos += m_WorkVec[2];
        {
            cVec from;
            cVec to;
            cVec hit;
            from = m_PosOld;
            to = *m_pPos;
            from.y += 1.0f;
            to.y += 1.0f;
            if (ChkLine(to, from, &hit, 0, 7, 0x1A4, 0, 0, 0, 0, 0, 0, true) == 1) {
                SetEffectPos((eEffDataType)0, (eEffId)16, 0, hit, 1.0f, -1);
            }

        }
        m_WorkTime[0] -= 1.0f;
        if (m_WorkTime[0] <= 0.0f) {
            if (m_Hp <= 0) {
                switch (field_0x564) {
                case OBJ_ID_EM60:
                case OBJ_ID_EM64:
                case OBJ_ID_EM65:
                    setRno(this, 2, 0, 0, 0);
                    return;
                }
            }
            setRno(this, 1, 8, 2, 0);
        }
        break;
    }
}
