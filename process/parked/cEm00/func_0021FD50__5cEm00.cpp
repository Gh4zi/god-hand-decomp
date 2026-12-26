/* func_0021FD50 of cEm00 (0x21fd50, 14,112 bytes): the state of an attack in several blows (m_Rno2 0/1 one attack, 2 to 7 start, run and end of a rush, 8 to 13 the chain of OBJ_ID_EM56 and EM7E).
 * 99.55%, 3532 of 3528 instructions; one place is left, the switch over the weapon field_0x6ec->m_Id in `case 2`.
 * The game: slti 0x363; bnel default; `li v0,0x363; b X` where X is the `beq a0,v0` behind `li v0,0x3B7`: the last jump pass has joined the tests for 0x363 and 0x3B7, but only the
 * branch, not the `li` (it needs two equal instructions or a label in front of the branch).
 * Excluded: one body for both, two equal bodies, `if (id == ..)` with either arm first, falling into the next case, ranges 0x363 to 0x367, 1,240 forms and orders in all.
 * `case OBJ_ID_OM63: if (id != OBJ_ID_OM63) {..} case OBJ_ID_OMB7: if (id == OBJ_ID_OMB7) ..` gives the joined form (99.91%) but the wrong effect number.
 * Next idea: a test that jumps to the arm of 285 from the default body, or an inline of cOmWeapon that asks for the two ids. */
void cEm00::func_0021FD50() {
    u32 motion;
    u32 seq;
    u16 flag;
    f32 ang;
    int frame = 10; /* how long the change to the motion takes */
    eEffDataType effectType = (eEffDataType)1250; /* 1250: none */
    eEffId effectId = (eEffId)1;
    int hasEffect;
    eEspEraseMode erase = (eEspEraseMode)0;
    cObj *pParent = 0;

    m_TexTime = 2;
    m_Flag2 |= FLAG2_BEFORE_BLOW;
    switch (field_0x564) {
    case OBJ_ID_EM0B:
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
    case OBJ_ID_EM25:
    case OBJ_ID_EM42:
    case OBJ_ID_EM43:
    case OBJ_ID_EM44:
    case OBJ_ID_EM4D:
    case OBJ_ID_EM60:
        if (m_Rno2 == 0) {
            m_Rno2 = 2;
        }
        break;
    case OBJ_ID_EM56:
    case OBJ_ID_EM7E:
        if (m_Rno2 == 0 && (irand() & 3)) {
            m_Rno2 = 8;
        }
        break;
    case OBJ_ID_EM23:
        if (m_Rno2 == 0 && field_0x6f4 == 0) {
            m_Rno2 = 2;
        }
        break;
    case OBJ_ID_EM04:
    case OBJ_ID_EM18:
    case OBJ_ID_EM1B:
    case OBJ_ID_EM1F:
    case OBJ_ID_EM2D:
    case OBJ_ID_EM5B:
        if (m_Rno2 == 0 && (irand() & 1)) {
            m_Rno2 = 2;
        }
        break;
    }
    if (field_0x6ec && m_Rno2 == 0) {
        m_Rno2 = 2;
    }
    switch (field_0x564) {
    case OBJ_ID_EM20:
    case OBJ_ID_EM21:
    case OBJ_ID_EM22:
        m_ModelFlag &= ~0x40000;
        break;
    }
    if (field_0x564 == OBJ_ID_EM3B) {
        field_0x16e4 = 60.0f;
    }
    ckAttackHit();
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        m_WorkTime[1] = 0.0f;
        m_WorkI[1] = 1;
        flag = getMotionFlag();
        switch (field_0x564) {
        case OBJ_ID_EM00:
        default:
            motion = m_pData[78] + (u32)m_pData;
            seq = m_pData[79] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[80] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
            setAttack1(5, 0, 61, -1, 0);
            setAttack2(10, 0, 55, -1, 0);
            break;
        case OBJ_ID_EM3B:
            motion = m_pData[78] + (u32)m_pData;
            seq = m_pData[79] + (u32)m_pData;
            m_WorkI[0] = 50;
            setAttack1(5, 0, 61, -1, 0);
            setAttack2(10, 0, 55, -1, 0);
            break;
        case OBJ_ID_EM01:
            motion = m_pData[93] + (u32)m_pData;
            seq = m_pData[94] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[95] + (u32)m_pData;
            }
            m_WorkI[0] = 60;
            setAttack(5, 0, 61, -1, 0);
            break;
        case OBJ_ID_EM28:
            motion = m_pData[93] + (u32)m_pData;
            seq = m_pData[94] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[95] + (u32)m_pData;
            }
            m_WorkI[0] = 90;
            setAttack1(5, 0, 61, -1, 0);
            setAttack2(10, 8, 55, -1, 0);
            break;
        case OBJ_ID_EM2B:
            motion = m_pData[90] + (u32)m_pData;
            seq = m_pData[91] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[92] + (u32)m_pData;
            }
            m_WorkI[0] = 60;
            setAttack1(5, 0, 61, -1, 0);
            setAttack2(10, 9, 55, -1, 0);
            break;
        case OBJ_ID_EM04:
        case OBJ_ID_EM5B:
            motion = m_pData[123] + (u32)m_pData;
            seq = m_pData[125] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[125] + (u32)m_pData;
            }
            m_WorkI[0] = 100;
            setAttack1(10, 9, 55, -1, 0);
            setAttack2(10, 8, 55, -1, 0);
            break;
        case OBJ_ID_EM3A:
            switch (irand() & 3) {
            case 0:
            default:
                motion = m_pData[78] + (u32)m_pData;
                seq = m_pData[79] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[80] + (u32)m_pData;
                }
                m_WorkI[0] = 50;
                setAttack1(5, 0, 61, -1, 0);
                setAttack2(10, 0, 55, -1, 0);
                break;
            case 1:
                motion = m_pData[433] + (u32)m_pData;
                seq = m_pData[434] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[435] + (u32)m_pData;
                }
                m_WorkI[0] = 50;
                setAttack1(5, 0, 61, -1, 0);
                setAttack2(10, 0, 62, -1, 0);
                break;
            case 2:
                motion = m_pData[90] + (u32)m_pData;
                seq = m_pData[91] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[92] + (u32)m_pData;
                }
                m_WorkI[0] = 60;
                setAttack1(5, 0, 61, -1, 0);
                setAttack2(10, 9, 55, -1, 0);
                break;
            case 3:
                motion = m_pData[448] + (u32)m_pData;
                seq = m_pData[449] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[435] + (u32)m_pData;
                }
                m_WorkI[0] = 75;
                setAttack1(10, 0, 55, -1, 0);
                setAttack2(10, 0, 62, -1, 0);
                break;
            }
            break;
        case OBJ_ID_EM14:
            motion = m_pData[1737] + (u32)m_pData;
            seq = m_pData[1738] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[1739] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
            setAttack1(5, 0, 61, -1, 0);
            setAttack2(10, 0, 55, 0, 246);
            break;
        case OBJ_ID_EM02:
        case OBJ_ID_EM03:
        case OBJ_ID_EM16:
            motion = m_pData[433] + (u32)m_pData;
            seq = m_pData[434] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[435] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
            setAttack1(5, 0, 61, -1, 0);
            setAttack2(10, 0, 62, -1, 0);
            break;
        case OBJ_ID_EM29:
            motion = m_pData[433] + (u32)m_pData;
            seq = m_pData[434] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[435] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
            setAttack1(5, 0, 61, -1, 0);
            setAttack2(10, 0, 62, -1, 0);
            break;
        case OBJ_ID_EM2A:
            if (irand() & 1) {
            motion = m_pData[433] + (u32)m_pData;
            seq = m_pData[434] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[435] + (u32)m_pData;
                }
                m_WorkI[0] = 50;
                setAttack1(5, 0, 61, -1, 0);
                setAttack2(10, 0, 62, -1, 0);
            } else {
            motion = m_pData[448] + (u32)m_pData;
            seq = m_pData[449] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[435] + (u32)m_pData;
                }
                m_WorkI[0] = 75;
                setAttack1(10, 0, 55, -1, 0);
                setAttack2(10, 0, 62, -1, 0);
            }
            break;
        case OBJ_ID_EM4B:
            motion = m_pData[457] + (u32)m_pData;
            seq = m_pData[458] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[459] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
            setAttack1(5, 0, 61, -1, 0);
            setAttack2(10, 0, 62, -1, 0);
            break;
        case OBJ_ID_EM13:
        case OBJ_ID_EM17:
            motion = m_pData[3021] + (u32)m_pData;
            seq = m_pData[3022] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3023] + (u32)m_pData;
                if (field_0x708) {
                    field_0x708->setActB26(1);
                }
            } else {
                if (field_0x708) {
                    field_0x708->setActB26(0);
                }
            }
            m_WorkI[0] = 50;
            setAttack1(5, 0, 61, -1, 0);
            setAttack2(10, 0, 62, -1, 0);
            break;
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM5A:
            if (field_0x6f0 && (m_TgtDistSq > 4.0f || (field_0x564 == OBJ_ID_EM1C && CoreSave.getGameLevel() >= 3))) {
                if (CoreSave.getGameLevel() == 5) {
                    field_0x6f0->setActA4(1);
                } else {
                    field_0x6f0->setActA4(0);
                }
                motion = m_pData[1119] + (u32)m_pData;
                seq = m_pData[1120] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1121] + (u32)m_pData;
                }
                m_WorkI[0] = 50;
                setAttack1(10, 20, 61, 0, 245);
                setAttack2(20, 20, 62, 0, 245);
            } else {
                switch (field_0x564) {
                default:
                    motion = m_pData[1104] + (u32)m_pData;
                    seq = m_pData[1105] + (u32)m_pData;

                    if (CoreSave.getGameLevel() == 5) {
                        seq = m_pData[1106] + (u32)m_pData;
                    }
                    m_WorkI[0] = 50;
                    setAttack1(5, 0, 61, -1, 0);
                    setAttack2(10, 0, 55, -1, 0);
                    break;
                case OBJ_ID_EM1A:
                    if (field_0x186b >= 6) {
                    motion = m_pData[1134] + (u32)m_pData;
                    seq = m_pData[1135] + (u32)m_pData;

                        if (CoreSave.getGameLevel() == 5) {
                            seq = m_pData[1136] + (u32)m_pData;
                        }
                        m_WorkI[0] = 70;
                        setAttack1(10, 9, 55, -1, 0);
                        setAttack2(10, 8, 55, -1, 0);
                    } else {
                    motion = m_pData[1104] + (u32)m_pData;
                    seq = m_pData[1105] + (u32)m_pData;

                        if (CoreSave.getGameLevel() == 5) {
                            seq = m_pData[1106] + (u32)m_pData;
                        }
                        m_WorkI[0] = 50;
                        setAttack1(5, 0, 61, -1, 0);
                        setAttack2(10, 0, 55, -1, 0);
                    }
                    break;
                case OBJ_ID_EM1C:
                    motion = m_pData[1137] + (u32)m_pData;
                    seq = m_pData[1138] + (u32)m_pData;

                    if (CoreSave.getGameLevel() == 5) {
                        seq = m_pData[1139] + (u32)m_pData;
                    }
                    m_WorkI[0] = 80;
                    setAttack1(10, 9, 55, -1, 0);
                    setAttack2(10, 8, 55, -1, 0);
                    break;
                case OBJ_ID_EM2C:
                    motion = m_pData[1134] + (u32)m_pData;
                    seq = m_pData[1135] + (u32)m_pData;

                    if (CoreSave.getGameLevel() == 5) {
                        seq = m_pData[1136] + (u32)m_pData;
                    }
                    m_WorkI[0] = 70;
                    setAttack1(10, 9, 55, -1, 0);
                    setAttack2(10, 8, 55, -1, 0);
                    break;
                case OBJ_ID_EM1D:
                case OBJ_ID_EM2E:
                    motion = m_pData[1137] + (u32)m_pData;
                    seq = m_pData[1138] + (u32)m_pData;

                    if (CoreSave.getGameLevel() == 5) {
                        seq = m_pData[1139] + (u32)m_pData;
                    }
                    m_WorkI[0] = 80;
                    setAttack1(10, 9, 55, -1, 0);
                    setAttack2(10, 8, 55, -1, 0);
                    break;
                case OBJ_ID_EM1E:
                case OBJ_ID_EM2F:
                case OBJ_ID_EM5A:
                    motion = m_pData[1140] + (u32)m_pData;
                    seq = m_pData[1141] + (u32)m_pData;

                    if (CoreSave.getGameLevel() == 5) {
                        seq = m_pData[1142] + (u32)m_pData;
                    }
                    m_WorkI[0] = 80;
                    setAttack1(10, 9, 55, -1, 0);
                    setAttack2(10, 8, 55, -1, 0);
                    break;
                case OBJ_ID_EM49:
                case OBJ_ID_EM4E:
                    switch (irand() & 1) {
                    case 0:
                    default:
                        motion = m_pData[1134] + (u32)m_pData;
                        seq = m_pData[1135] + (u32)m_pData;

                        if (CoreSave.getGameLevel() == 5) {
                            seq = m_pData[1136] + (u32)m_pData;
                        }
                        m_WorkI[0] = 70;
                        setAttack1(10, 9, 55, -1, 0);
                        setAttack2(10, 8, 55, -1, 0);
                        break;
                    case 1:
                        motion = m_pData[1140] + (u32)m_pData;
                        seq = m_pData[1141] + (u32)m_pData;

                        if (CoreSave.getGameLevel() == 5) {
                            seq = m_pData[1142] + (u32)m_pData;
                        }
                        m_WorkI[0] = 80;
                        setAttack1(10, 9, 55, -1, 0);
                        setAttack2(10, 8, 55, -1, 0);
                        break;
                    }
                    break;
                }
            }
            break;
        case OBJ_ID_EM52:
            switch (irand() & 3) {
            case 0:
            default:
                motion = m_pData[2384] + (u32)m_pData;
                seq = m_pData[2385] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[2386] + (u32)m_pData;
                }
                m_WorkI[0] = 50;
                setAttack1(10, 0, 55, -1, 0);
                setAttack2(10, 0, 62, -1, 0);
                break;
            case 1:
                motion = m_pData[1137] + (u32)m_pData;
                seq = m_pData[1138] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1139] + (u32)m_pData;
                }
                m_WorkI[0] = 80;
                setAttack1(10, 9, 55, -1, 0);
                setAttack2(10, 8, 55, -1, 0);
                break;
            case 2:
                motion = m_pData[1134] + (u32)m_pData;
                seq = m_pData[1135] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1136] + (u32)m_pData;
                }
                m_WorkI[0] = 70;
                setAttack1(10, 9, 55, -1, 0);
                setAttack2(10, 8, 55, -1, 0);
                break;
            case 3:
                motion = m_pData[1140] + (u32)m_pData;
                seq = m_pData[1141] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1142] + (u32)m_pData;
                }
                m_WorkI[0] = 70;
                setAttack1(10, 9, 55, -1, 0);
                setAttack2(10, 8, 55, -1, 0);
                break;
            }
            break;
        case OBJ_ID_EM0C:
        case OBJ_ID_EM4F:
            motion = m_pData[1984] + (u32)m_pData;
            seq = m_pData[1985] + (u32)m_pData;
            m_WorkI[0] = 50;
            setAttack(5, 0, 61, 0, 240);
            break;
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
            motion = m_pData[1647] + (u32)m_pData;
            seq = m_pData[1649] + (u32)m_pData;
            if (CoreSave.getGameLevel() >= 2 && (irand() & 1)) {
                seq = m_pData[1648] + (u32)m_pData;
            }
            m_WorkI[0] = 70;
            setAttack1(30, 0, 61, 1, 40);
            setAttack2(40, 0, 62, 1, 40);
            break;
        case OBJ_ID_EM60:
            motion = m_pData[1647] + (u32)m_pData;
            seq = m_pData[1648] + (u32)m_pData;
            if (CoreSave.getGameLevel() >= 2 && (irand() & 1)) {
                seq = m_pData[1649] + (u32)m_pData;
            }
            m_WorkI[0] = 70;
            setAttack1(60, 0, 61, 1, 40);
            setAttack2(80, 0, 62, 1, 40);
            break;
        case OBJ_ID_EM05:
        case OBJ_ID_EM07:
        case OBJ_ID_EM24:
            motion = m_pData[1401] + (u32)m_pData;
            seq = m_pData[1402] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[1403] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
            setAttack1(5, 0, 61, -1, 0);
            setAttack2(10, 0, 62, -1, 0);
            break;
        case OBJ_ID_EM41:
            motion = m_pData[3737] + (u32)m_pData;
            seq = m_pData[3738] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3739] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
            setAttack1(5, 0, 55, -1, 0);
            setAttack2(10, 3, 60, -1, 0);
            break;
        case OBJ_ID_EM06:
        case OBJ_ID_EM08:
            motion = m_pData[1401] + (u32)m_pData;
            seq = m_pData[1402] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[1403] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
            setAttack1(5, 0, 61, 0, 240);
            setAttack2(10, 0, 62, 0, 240);
            break;
        case OBJ_ID_EM09:
            pParent = field_0x704;
            effectType = (eEffDataType)97;
            effectId = (eEffId)16;
            erase = eEspEraseMode_2;
            if (irand() & 1) {
            motion = m_pData[3380] + (u32)m_pData;
            seq = m_pData[3381] + (u32)m_pData;
                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3382] + (u32)m_pData;
                } else {
                    effectId = (eEffId)15;
                }
                m_WorkI[0] = 90;
                setAttack1(30, 22, 55, 0, 240);
                setAttack2(50, 22, 62, 0, 240);
            } else {
            motion = m_pData[3377] + (u32)m_pData;
            seq = m_pData[3378] + (u32)m_pData;
                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3379] + (u32)m_pData;
                    effectId = (eEffId)14;
                } else {
                    effectId = (eEffId)13;
                }
                m_WorkI[0] = 90;
                setAttack1(30, 22, 55, 0, 240);
                setAttack2(50, 23, 62, 0, 240);
            }
            break;
        case OBJ_ID_EM1F:
            pParent = field_0x704;
            effectType = (eEffDataType)119;
            effectId = (eEffId)13;
            erase = eEspEraseMode_2;
            if (irand() & 1) {
            motion = m_pData[3412] + (u32)m_pData;
            seq = m_pData[3413] + (u32)m_pData;
                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3414] + (u32)m_pData;
                } else {
                    effectId = (eEffId)12;
                }
                m_WorkI[0] = 90;
                setAttack1(20, 24, 55, 0, 240);
                setAttack2(30, 24, 62, 0, 240);
            } else {
            motion = m_pData[3420] + (u32)m_pData;
            seq = m_pData[3421] + (u32)m_pData;
                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3422] + (u32)m_pData;
                    effectId = (eEffId)18;
                } else {
                    effectId = (eEffId)17;
                }
                m_WorkI[0] = 90;
                setAttack1(20, 22, 55, 0, 240);
                setAttack2(30, 23, 62, 0, 240);
            }
            break;
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
            if (m_Flag2 & 0x80) {
            motion = m_pData[2235] + (u32)m_pData;
            seq = m_pData[2236] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[2237] + (u32)m_pData;
                }
                setAttack(50, 10, 62, -1, 0);
                m_WorkI[2] = 0;
            } else {
            motion = m_pData[2241] + (u32)m_pData;
            seq = m_pData[2242] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[2242] + (u32)m_pData;
                }
                m_WorkI[0] = 55;
                m_WorkI[2] = 1;
            }
            m_WorkTime[1] = 40.0f;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2932] + (u32)m_pData;
            seq = m_pData[2933] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[2934] + (u32)m_pData;
            }
            m_WorkI[0] = 75;
            if (CoreSave.getGameLevel() == 5) {
                m_WorkI[0] = 58;
            }
            setAttack1(20, 46, 55, -1, 0);
            setAttack2(30, 45, 62, -1, 0);
            m_WorkTime[1] = 30.0f;
            break;
        case OBJ_ID_EM56:
        case OBJ_ID_EM7E:
            if (field_0x564 == OBJ_ID_EM56 || (irand() & 1)) {
            motion = m_pData[2840] + (u32)m_pData;
            seq = m_pData[2842] + (u32)m_pData;
                m_WorkI[0] = 80;
                frame = 3;
                setAttack1(30, 0, 55, -1, 0);
                setAttack2(50, 2, 62, -1, 0);
                m_WorkTime[1] = 30.0f;
            } else {
            motion = m_pData[2678] + (u32)m_pData;
            seq = m_pData[2679] + (u32)m_pData;
                m_WorkI[0] = 40;
                frame = 3;
                setAttack1(30, 0, 55, -1, 0);
                setAttack2(50, 2, 62, -1, 0);
                m_WorkTime[1] = 30.0f;
            }
            break;
        case OBJ_ID_EM18:
        case OBJ_ID_EM46:
            switch (irand() & 3) {
            case 0:
            default:
                setAttack(30, 0, 55, -1, 0);
                motion = m_pData[3800] + (u32)m_pData;
                seq = m_pData[3801] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3802] + (u32)m_pData;
                }
                m_WorkI[0] = 75;
                break;
            case 1:
                setAttack(30, 0, 55, -1, 0);
                motion = m_pData[3803] + (u32)m_pData;
                seq = m_pData[3804] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3805] + (u32)m_pData;
                }
                m_WorkI[0] = 80;
                break;
            case 2:
                setAttack(30, 0, 55, -1, 0);
                motion = m_pData[3806] + (u32)m_pData;
                seq = m_pData[3807] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3808] + (u32)m_pData;
                }
                m_WorkI[0] = 110;
                break;
            case 3:
                setAttack(30, 0, 55, -1, 0);
                motion = m_pData[3809] + (u32)m_pData;
                seq = m_pData[3810] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3811] + (u32)m_pData;
                }
                m_WorkI[0] = 95;
                break;
            }
            break;
        case OBJ_ID_EM47:
            motion = m_pData[3854] + (u32)m_pData;
            seq = m_pData[3855] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3856] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
            setAttack(30, 0, 55, -1, 0);
            break;
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            motion = m_pData[2057] + (u32)m_pData;
            seq = m_pData[2058] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[2059] + (u32)m_pData;
            }
            m_WorkI[0] = 100;
            setAttack1(10, 0, 55, -1, 0);
            setAttack2(10, 0, 62, -1, 0);
            break;
        }
        m_WorkI[3] = 0;
        SetMotion(this, motion, seq, frame, 0.0f, flag, 0);
        hasEffect = effectType != 1250;
        if (hasEffect) {
            SetMotionEffect(this, effectType, effectId, 0, erase, pParent);
        }
        m_WorkTime[0] = m_Rot.y;
        m_Rno2++;
    case 1:
        if (m_WorkTime[1] > 0.0f) {
            m_Flag |= FLAG_ARMOR;
            m_WorkTime[1] -= m_MotionSpeed;
        }
        if (field_0x564 == OBJ_ID_EM08 && field_0x700 && field_0x700->isBoomerang() == 0) {
            m_Flag |= 0x80000000;
        }
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
            m_WorkTime[0] += ang;
            m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (moveMotion(this)) {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
            setNextAfterAttack();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 2:
        m_IsAttackHit = 0;
        m_WorkTime[1] = 0.0f;
        m_WorkI[1] = 1;
        flag = getMotionFlag();
        switch (field_0x564) {
        default:
            motion = m_pData[1823] + (u32)m_pData;
            seq = m_pData[1824] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[1825] + (u32)m_pData;
            }
            setAttack1(5, 0, 61, -1, 0);
            setAttack2(10, 0, 62, -1, 0);
            break;
        case OBJ_ID_EM22:
            motion = m_pData[1823] + (u32)m_pData;
            seq = m_pData[1826] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[1827] + (u32)m_pData;
            }
            setAttack1(5, 0, 61, -1, 0);
            setAttack2(10, 0, 62, -1, 0);
            break;
        case OBJ_ID_EM21:
            motion = m_pData[1823] + (u32)m_pData;
            seq = m_pData[1824] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[1825] + (u32)m_pData;
            }
            setAttack1(5, 0, 61, 0, 240);
            setAttack2(10, 0, 62, 0, 240);
            break;
        case OBJ_ID_EM0B:
            motion = m_pData[1904] + (u32)m_pData;
            seq = m_pData[1905] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[1906] + (u32)m_pData;
            }
            setAttack1(5, 0, 55, 0, 273);
            setAttack2(10, 0, 62, 0, 273);
            break;
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
            motion = m_pData[3461] + (u32)m_pData;
            seq = m_pData[3462] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3463] + (u32)m_pData;
            }
            setAttack1(5, 0, 55, -1, 0);
            setAttack2(10, 0, 62, -1, 0);
            break;
        case OBJ_ID_EM44:
            motion = m_pData[3470] + (u32)m_pData;
            seq = m_pData[3471] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3472] + (u32)m_pData;
            }
            setAttack1(5, 0, 55, -1, 0);
            setAttack2(10, 0, 62, -1, 0);
            break;
        case OBJ_ID_EM60:
            motion = m_pData[3129] + (u32)m_pData;
            seq = m_pData[3130] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3131] + (u32)m_pData;
            }
            setAttack(30, 50, 62, -1, 0);
            m_WorkTime[1] = 45.0f;
            break;
        case OBJ_ID_EM23:
            motion = m_pData[2935] + (u32)m_pData;
            seq = m_pData[2936] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[2937] + (u32)m_pData;
            }
            setAttack1(5, 0, 55, -1, 0);
            setAttack2(10, 3, 62, -1, 0);
            m_WorkTime[1] = 30.0f;
            break;
        case OBJ_ID_EM1F:
            motion = m_pData[3423] + (u32)m_pData;
            seq = m_pData[3424] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3425] + (u32)m_pData;
            }
            setAttack1(15, 22, 55, -1, 0);
            setAttack2(15, 22, 62, -1, 0);
            break;
        case OBJ_ID_EM25:
        case OBJ_ID_EM4D:
            motion = m_pData[3896] + (u32)m_pData;
            seq = m_pData[3897] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3898] + (u32)m_pData;
            }
            setAttack1(10, 0, 55, 0, 240);
            setAttack2(10, 0, 62, 0, 240);
            break;
        case OBJ_ID_EM04:
        case OBJ_ID_EM5B:
            motion = m_pData[143] + (u32)m_pData;
            seq = m_pData[144] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[145] + (u32)m_pData;
            }
            setAttack1(5, 0, 55, -1, 0);
            setAttack2(10, 0, 62, -1, 0);
            break;
        case OBJ_ID_EM18:
            motion = m_pData[3812] + (u32)m_pData;
            seq = m_pData[3813] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[3814] + (u32)m_pData;
            }
            setAttack(30, 0, 55, -1, 0);
            break;
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM5A:
            motion = m_pData[1143] + (u32)m_pData;
            seq = m_pData[1144] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[1145] + (u32)m_pData;
            }
            setAttack(10, 9, 55, -1, 0);
            break;
        }
        if (field_0x6ec) {
        motion = m_pData[304] + (u32)m_pData;
        seq = m_pData[305] + (u32)m_pData;

            if (CoreSave.getGameLevel() == 5) {
                seq = m_pData[306] + (u32)m_pData;
            }
            switch (field_0x6ec->m_Id) {
            case OBJ_ID_OM62:
                setAttack1(20, 19, 58, 0, 274);
                setAttack2(40, 18, 59, 0, 274);
                break;
            case OBJ_ID_OM63:
            case OBJ_ID_OMB7:
                setAttack1(20, 19, 58, 0, 285);
                setAttack2(40, 18, 59, 0, 285);
                break;
            case OBJ_ID_OM80:
                setAttack1(5, 19, 58, 0, 234);
                setAttack2(10, 18, 59, 0, 234);
                break;
            case OBJ_ID_OM61:
            case OBJ_ID_OM68:
            default:
                setAttack1(20, 19, 58, 0, 273);
                setAttack2(40, 18, 59, 0, 273);
                break;
            case OBJ_ID_OM79:
                setAttack1(20, 19, 56, 0, 274);
                setAttack2(40, 18, 57, 0, 274);
                break;
            }
        }
        m_WorkI[3] = 0;
        SetMotion(this, motion, seq, 5, 0.0f, flag, 0);
        m_WorkTime[0] = m_Rot.y;
        m_Rno2++;
    case 3:
        ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        m_WorkTime[0] += ang;
        m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
        m_Rot.y += ang;
        m_Rot.y = Adjust_theta(m_Rot.y);
        if (m_WorkTime[1] > 0.0f) {
            m_Flag |= FLAG_ARMOR;
            m_WorkTime[1] -= m_MotionSpeed;
        }
        if (moveMotion(this)) {
            if (g_EmManage.CkPlSorry() || g_EmManage.CkPlCatched()) {
                m_Rno2 = 6;
                break;
            }
            m_Rno2 = 4;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    case 4:
        flag = getMotionFlag();
        if (field_0x6ec) {
            motion = m_pData[307] + (u32)m_pData;
            if (CoreSave.getGameLevel() == 5) {
                SetMotion(this, motion, m_pData[308] + (u32)m_pData, 2, 0.0f, flag, 0);
                SetMotionEffect(this, (eEffDataType)88, (eEffId)129, 0, eEspEraseMode_2, field_0x6ec);
            } else {
                SetMotion(this, motion, m_pData[308] + (u32)m_pData, 2, 0.0f, flag, 0);
                SetMotionEffect(this, (eEffDataType)88, (eEffId)124, 0, eEspEraseMode_2, field_0x6ec);
            }
        } else {
            switch (field_0x564) {
            default:
                motion = m_pData[1828] + (u32)m_pData;
                seq = m_pData[1829] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1830] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM22:
                motion = m_pData[1828] + (u32)m_pData;
                seq = m_pData[1831] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1832] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM0B:
                motion = m_pData[1907] + (u32)m_pData;
                seq = m_pData[1908] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1909] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM42:
            case OBJ_ID_EM43:
                motion = m_pData[3464] + (u32)m_pData;
                seq = m_pData[3465] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3466] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM44:
                motion = m_pData[3473] + (u32)m_pData;
                seq = m_pData[3474] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3475] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM60:
                motion = m_pData[3132] + (u32)m_pData;
                seq = m_pData[3133] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3134] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM23:
                motion = m_pData[2938] + (u32)m_pData;
                seq = m_pData[2939] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[2940] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM1F:
                motion = m_pData[3426] + (u32)m_pData;
                seq = m_pData[3427] + (u32)m_pData;
                pParent = field_0x704;
                effectType = (eEffDataType)119;
                effectId = (eEffId)20;
                erase = eEspEraseMode_2;
                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3428] + (u32)m_pData;
                } else {
                    effectId = (eEffId)19;
                }
                break;
            case OBJ_ID_EM25:
            case OBJ_ID_EM4D:
                motion = m_pData[3899] + (u32)m_pData;
                seq = m_pData[3900] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3901] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM04:
            case OBJ_ID_EM5B:
                motion = m_pData[146] + (u32)m_pData;
                seq = m_pData[147] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[148] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM18:
                motion = m_pData[3815] + (u32)m_pData;
                seq = m_pData[3816] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3817] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM1A:
            case OBJ_ID_EM1B:
            case OBJ_ID_EM1C:
            case OBJ_ID_EM1D:
            case OBJ_ID_EM1E:
            case OBJ_ID_EM2C:
            case OBJ_ID_EM2D:
            case OBJ_ID_EM2E:
            case OBJ_ID_EM2F:
            case OBJ_ID_EM48:
            case OBJ_ID_EM49:
            case OBJ_ID_EM4C:
            case OBJ_ID_EM4E:
            case OBJ_ID_EM5A:
                motion = m_pData[1146] + (u32)m_pData;
                seq = m_pData[1147] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1148] + (u32)m_pData;
                }
                break;
            }
            SetMotion(this, motion, seq, 2, 0.0f, flag, 0);
            hasEffect = effectType != 1250;
            if (hasEffect) {
                SetMotionEffect(this, effectType, effectId, 0, erase, pParent);
            }
        }
        m_StateTimer = 1;
        if (CoreSave.getGameLevel() >= 3 && (irand() & 1)) {
            m_StateTimer = 2;
        }
        switch (field_0x564) {
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM27:
        case OBJ_ID_EM28:
        case OBJ_ID_EM29:
        case OBJ_ID_EM2A:
        case OBJ_ID_EM2B:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM3A:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4B:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM5A:
            if (irand() & 1) {
                m_StateTimer++;
            }
            break;
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
            switch (irand() % 3) {
            case 0:
            default:
                m_StateTimer = 3;
                break;
            case 1:
                m_StateTimer = 4;
                break;
            case 2:
                m_StateTimer = 5;
                break;
            }
            break;
        case OBJ_ID_EM23:
        case OBJ_ID_EM60:
            m_StateTimer = 2;
            if (CoreSave.getGameLevel() >= 3 && (irand() & 1)) {
                m_StateTimer = 3;
            }
            break;
        case OBJ_ID_EM1F:
            switch (irand() % 3) {
            case 0:
            default:
                m_StateTimer = 3;
                break;
            case 1:
                m_StateTimer = 4;
                break;
            case 2:
                m_StateTimer = 5;
                break;
            }
            break;
        }
        m_Rno2++;
    case 5:
        ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
        m_WorkTime[0] += ang;
        m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
        m_Rot.y += ang;
        m_Rot.y = Adjust_theta(m_Rot.y);
        if (moveMotion(this)) {
            m_StateTimer--;
            if (field_0x564 != OBJ_ID_EM60) {
                if (m_StateTimer <= 0 || m_TgtDistSq > 16.0f) {
                    m_Rno2 = 6;
                }
            } else if (m_StateTimer <= 0) {
                m_Rno2 = 6;
            }
            if (m_IsAttackHit) {
                m_Rno2 = 6;
            }
            if (g_EmManage.CkPlSorry() || g_EmManage.CkPlCatched()) {
                m_Rno2 = 6;
            }
        }
        if (field_0x564 == OBJ_ID_EM04) {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(2.0f);
        } else {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
        }
        if (field_0x564 == OBJ_ID_EM60) {
            if ((field_0x3ac & SEQ_BLOW1) && ckCatchPlayer()) {
                ((pl00 *)Getplayer())->setCatched(this, 11);
                setRno(this, 0, 92, 0, 0);
                return;
            }
            field_0x3ac &= ~SEQ_BLOW1;
        }
        break;
    case 6:
        flag = getMotionFlag();
        if (field_0x6ec) {
            motion = m_pData[312] + (u32)m_pData;
            switch (field_0x6ec->m_Id) {
            case OBJ_ID_OM61:
            case OBJ_ID_OM63:
            case OBJ_ID_OM80:
            case OBJ_ID_OMB7:
            default:
                if (CoreSave.getGameLevel() == 5) {
                    SetMotion(this, motion, m_pData[313] + (u32)m_pData, 2, 0.0f, flag, 0);
                    SetMotionEffect(this, (eEffDataType)88, (eEffId)130, 0, eEspEraseMode_2, field_0x6ec);
                } else {
                    SetMotion(this, motion, m_pData[313] + (u32)m_pData, 2, 0.0f, flag, 0);
                    SetMotionEffect(this, (eEffDataType)88, (eEffId)125, 0, eEspEraseMode_2, field_0x6ec);
                }
                break;
            case OBJ_ID_OM62:
            case OBJ_ID_OM68:
            case OBJ_ID_OM79:
                if (CoreSave.getGameLevel() == 5) {
                    SetMotion(this, motion, m_pData[314] + (u32)m_pData, 2, 0.0f, flag, 0);
                    SetMotionEffect(this, (eEffDataType)88, (eEffId)130, 0, eEspEraseMode_2, field_0x6ec);
                } else {
                    SetMotion(this, motion, m_pData[314] + (u32)m_pData, 2, 0.0f, flag, 0);
                    SetMotionEffect(this, (eEffDataType)88, (eEffId)125, 0, eEspEraseMode_2, field_0x6ec);
                }
                break;
            }
        } else {
            switch (field_0x564) {
            default:
                motion = m_pData[1833] + (u32)m_pData;
                seq = m_pData[1834] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1835] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM22:
                motion = m_pData[1833] + (u32)m_pData;
                seq = m_pData[1836] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1837] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM0B:
                motion = m_pData[1910] + (u32)m_pData;
                seq = m_pData[1911] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1912] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM42:
            case OBJ_ID_EM43:
                motion = m_pData[3467] + (u32)m_pData;
                seq = m_pData[3468] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3469] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM44:
                motion = m_pData[3476] + (u32)m_pData;
                seq = m_pData[3477] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3478] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM60:
                motion = m_pData[3135] + (u32)m_pData;
                seq = m_pData[3136] + (u32)m_pData;
                break;
            case OBJ_ID_EM23:
                motion = m_pData[2941] + (u32)m_pData;
                seq = m_pData[2942] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[2943] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM1F:
                motion = m_pData[3429] + (u32)m_pData;
                seq = m_pData[3430] + (u32)m_pData;
                pParent = field_0x704;
                effectType = (eEffDataType)119;
                effectId = (eEffId)22;
                erase = eEspEraseMode_2;
                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3431] + (u32)m_pData;
                } else {
                    effectId = (eEffId)21;
                }
                break;
            case OBJ_ID_EM25:
            case OBJ_ID_EM4D:
                motion = m_pData[3902] + (u32)m_pData;
                seq = m_pData[3903] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3904] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM04:
            case OBJ_ID_EM5B:
                motion = m_pData[149] + (u32)m_pData;
                seq = m_pData[150] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[151] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM18:
                motion = m_pData[3818] + (u32)m_pData;
                seq = m_pData[3819] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[3820] + (u32)m_pData;
                }
                break;
            case OBJ_ID_EM1A:
            case OBJ_ID_EM1B:
            case OBJ_ID_EM1C:
            case OBJ_ID_EM1D:
            case OBJ_ID_EM1E:
            case OBJ_ID_EM2C:
            case OBJ_ID_EM2D:
            case OBJ_ID_EM2E:
            case OBJ_ID_EM2F:
            case OBJ_ID_EM48:
            case OBJ_ID_EM49:
            case OBJ_ID_EM4C:
            case OBJ_ID_EM4E:
            case OBJ_ID_EM5A:
                motion = m_pData[1149] + (u32)m_pData;
                seq = m_pData[1150] + (u32)m_pData;

                if (CoreSave.getGameLevel() == 5) {
                    seq = m_pData[1151] + (u32)m_pData;
                }
                break;
            }
            SetMotion(this, motion, seq, 2, 0.0f, flag, 0);
            hasEffect = effectType != 1250;
            if (hasEffect) {
                SetMotionEffect(this, effectType, effectId, 0, erase, pParent);
            }
        }
        m_WorkI[0] = 10;
        m_IsAttackHit = 0;
        m_Rno2++;
    case 7:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            ang = Turn_dest(*m_pPos, m_WorkTime[0], *Getplayer()->m_pPos, m_MotionSpeed * (PI / 32.0f));
            m_WorkTime[0] += ang;
            m_WorkTime[0] = Adjust_theta(m_WorkTime[0]);
            m_Rot.y += ang;
            m_Rot.y = Adjust_theta(m_Rot.y);
        }
        if (moveMotion(this)) {
            switch (field_0x564) {
            case OBJ_ID_EM20:
            case OBJ_ID_EM21:
            case OBJ_ID_EM22:
                setRno(this, 0, 18, 0, 1);
                return;
            case OBJ_ID_EM0B:
            case OBJ_ID_EM1A:
            case OBJ_ID_EM1B:
            case OBJ_ID_EM1C:
            case OBJ_ID_EM1D:
            case OBJ_ID_EM1E:
            case OBJ_ID_EM1F:
            case OBJ_ID_EM23:
            case OBJ_ID_EM25:
            case OBJ_ID_EM2C:
            case OBJ_ID_EM2D:
            case OBJ_ID_EM2E:
            case OBJ_ID_EM2F:
            case OBJ_ID_EM42:
            case OBJ_ID_EM43:
            case OBJ_ID_EM44:
            case OBJ_ID_EM48:
            case OBJ_ID_EM49:
            case OBJ_ID_EM4C:
            case OBJ_ID_EM4D:
            case OBJ_ID_EM4E:
            case OBJ_ID_EM5A:
            default:
                addNullSpeed_Rotation(1.0f);
                addNullSpeed(1.0f);
                setNextAfterAttack();
                return;
            }
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (m_IsAttackHit) {
            m_WorkI[1] = 0;
        }
        break;
    case 8:
        m_IsAttackHit = 0;
        m_WorkI[1] = 1;
        flag = getMotionFlag();
        if (m_TgtDistSq > 4.0f) {
        motion = m_pData[2755] + (u32)m_pData;
        seq = m_pData[2756] + (u32)m_pData;

            if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                seq = m_pData[2757] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
            setAttack(40, 0, 55, -1, 0);
        } else if (field_0x564 == OBJ_ID_EM56 || (irand() & 1)) {
        motion = m_pData[2708] + (u32)m_pData;
        seq = m_pData[2709] + (u32)m_pData;

            if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                seq = m_pData[2710] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
            setAttack(15, 0, 61, -1, 0);
        } else {
        motion = m_pData[2774] + (u32)m_pData;
        seq = m_pData[2775] + (u32)m_pData;

            if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                seq = m_pData[2776] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
            setAttack(15, 0, 61, -1, 0);
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 9:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
            setNextAfterAttack();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if (field_0x3ac & SEQ_NEXT) {
            if (m_TgtDistSq < 16.0f && m_TgtDistSq > 6.25f && (irand() & 1)) {
                if (irand() & 1) {
                    setRno(this, 0, 75, 0, 0);
                } else {
                    setRno(this, 0, 23, 0, 0);
                }
            } else {
                if (irand() & 1) {
                    setRno(this, 0, 75, 0, 0);
                    return;
                }
                m_Rno2++;
                return;
            }
        }
        break;
    case 10:
        m_IsAttackHit = 0;
        m_WorkI[1] = 1;
        flag = getMotionFlag();
        if (irand() & 1) {
            setAttack1(30, 0, 55, -1, 0);
            setAttack2(30, 0, 55, -1, 0);
            motion = m_pData[2758] + (u32)m_pData;
            seq = m_pData[2759] + (u32)m_pData;

            if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                seq = m_pData[2760] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
        } else if (field_0x564 == OBJ_ID_EM56 || (irand() & 1)) {
            setAttack(15, 0, 61, -1, 0);
            motion = m_pData[2711] + (u32)m_pData;
            seq = m_pData[2712] + (u32)m_pData;

            if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                seq = m_pData[2713] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
        } else {
            setAttack(15, 0, 61, -1, 0);
            motion = m_pData[2777] + (u32)m_pData;
            seq = m_pData[2778] + (u32)m_pData;

            if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                seq = m_pData[2779] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 11:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
            setNextAfterAttack();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        if ((field_0x3ac & SEQ_NEXT) && m_TgtDistSq < 16.0f) {
            if (m_TgtDistSq > 6.25f && (irand() & 1)) {
                if (irand() % 3 == 0) {
                    setRno(this, 0, 75, 0, 0);
                } else {
                    setRno(this, 0, 23, 0, 0);
                }
            } else {
                m_Rno2++;
            }
        }
        break;
    case 12:
        m_IsAttackHit = 0;
        m_WorkI[1] = 1;
        flag = getMotionFlag();
        if (irand() & 1) {
            setAttack(50, 0, 62, -1, 0);
            motion = m_pData[2765] + (u32)m_pData;
            seq = m_pData[2766] + (u32)m_pData;

            if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                seq = m_pData[2767] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
        } else {
            setAttack(50, 0, 62, -1, 0);
            motion = m_pData[2723] + (u32)m_pData;
            seq = m_pData[2724] + (u32)m_pData;

            if (m_Flag2 & FLAG2_SUNGLASS_OFF) {
                seq = m_pData[2725] + (u32)m_pData;
            }
            m_WorkI[0] = 50;
        }
        SetMotion(this, motion, seq, 3, 0.0f, flag, 0);
        m_Rno2++;
    case 13:
        if (m_WorkI[0]) {
            m_WorkI[0]--;
            SetTgtTurn(*Getplayer()->m_pPos, m_MotionSpeed * (PI / 16.0f));
        }
        if (moveMotion(this)) {
            addNullSpeed_Rotation(1.0f);
            addNullSpeed(1.0f);
            setNextAfterAttack();
            return;
        }
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    switch (field_0x564) {
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        if (m_WorkI[2]) {
            if (field_0x3ac & SEQ_BLOW2) {
                setAttack(30, 38, 56, 0, 245);
            }
            if (field_0x3ac & SEQ_BLOW1) {
                setAttack(30, 39, 56, 0, 245);
            }
            if ((field_0x3ac & SEQ_BLOW) == SEQ_BLOW) {
                setAttack(50, 40, 56, 0, 245);
            }
        }
        break;
    }
    if (m_WorkI[1]) {
        moveAttack();
    }
    if (CoreSave.getGameLevel() >= 3 && !isDizzy() && m_IsAttackHit == 0 && (field_0x3ac & SEQ_NEXT) && setNextAttack()) {
        return;
    }
    if (field_0x3ac & SEQ_BLOW) {
        m_WorkI[3] = 1;
    }
    if (m_WorkI[3]) {
        m_Flag2 &= ~FLAG2_BEFORE_BLOW;
    }
}
