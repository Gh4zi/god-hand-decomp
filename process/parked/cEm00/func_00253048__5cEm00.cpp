/* 99.9%: only the store of dir.y in front of 'dir *= pPl->m_Mtx' stands one place too early (the game: x, the address of dir, y).
   Excluded: y before x, x = y = 0, both in front of the switch, sceVu0ApplyMatrix by name */
void cEm00::func_00253048() {
    u16 flag;
    u32 motion;
    u32 seq;

    cPlBase *pPl = Getplayer();
    cVec dir;
    m_Flag |= 0x1020;
    switch (m_Rno2) {
    case 0:
        dropWeapon();
        field_0x17c2 = 0;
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
            switch (irand() & 1) {
            default:
            case 0:
                motion = m_pData[3290] + (u32)m_pData;
                seq = m_pData[3291] + (u32)m_pData;
                if (m_pEm63) {
                    m_pEm63->setMove_09(0);
                }
                break;
            case 1:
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
        SetMotion(this, motion, seq, 0, 0.0f, flag, 0);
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
        if (m_Hp <= 0) {
            dropItem();
            if (field_0x564 != OBJ_ID_EM1F || !(m_Flag2 & 0x100000)) {
                func_00273630();
                if (checkDeadFlag() == 0 && m_DeadFlagNo != 0xFF) {
                    CoreSave.addKillEmNum();
                    setDeadFlag();
                }
            }
        }
        m_MutekiTime = 0.0f;
        m_WorkTime[0] = 30.0f;
        m_Rno2++;
    case 1:
        SetTgtTurn(*Getplayer()->m_pPos, PI / 16.0f);
        m_Flag |= 0x10000;
        switch (field_0x564) {
        default:
            dir.z = 1.0f;
            break;
        case OBJ_ID_EM60:
            dir.z = 1.5f;
            break;
        case OBJ_ID_EM64:
            dir.z = 4.0f;
            break;
        case OBJ_ID_EM65:
            dir.z = 3.0f;
            break;
        }
        dir.x = 0.0f;
        dir.y = 0.0f;
        dir *= pPl->m_Mtx;
        dir = dir - *m_pPos;
        f32 distance = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        if (distance > 0.0f) {
            dir = dir.normalize();
            dir *= distance * 0.2f;
            *m_pPos += dir;
        }
        cVec ground;
        AK_HIT_INFO *info;
        f32 y;
        m_FloorAttr = 0;
        field_0x480.x = 0.0f;
        field_0x480.y = 1.0f;
        field_0x480.z = 0.0f;
        if (ChkCollScrGround(*this, 10.0f, &ground, &field_0x480, &info)) {
            y = ground.y;
            m_FloorAttr = info->m_Material;
        } else {
            y = m_pPos->y - 10.0f;
            field_0x480.x = 0.0f;
            field_0x480.y = 1.0f;
            field_0x480.z = 0.0f;
        }
        if (m_pPos->y < y) {
            m_pPos->y = y;
            field_0x1710 = 0.0f;
            m_Flag |= 0x4000000;
        }
        moveMotion(this);
        m_WorkTime[0] -= m_MotionSpeed;
        if (m_WorkTime[0] <= 0.0f) {
            m_Stun = 0x1869F;
            ckStun();
            if (isDizzy()) {
                setDizzy();
            } else {
                setNextAfterAttack();
            }
        }
        break;
    }
    field_0x3ac |= 4;
}
