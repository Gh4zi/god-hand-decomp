/* Move of cEm00 (0x208be0, 5,524 bytes): 99.42%, 1381 of 1381 instructions, one instruction stands elsewhere.
 * `addiu s0,sp,0x70` (the address of `hit`, used in both blocks and by the result of `*m_pPos - posOld`) is set in front of ChkHit(), here behind it, before the branch of the test for OBJ_ID_EM6A.
 * Proven by a trial: an address taken in the source in front of ChkHit gives exactly the game's order, but a variable of its own there moves the frame by 16 bytes. The frame is right as it stands.
 * Excluded: an inline function for all of it, from ChkHit on, the walls, the ground or both (10.0f and the addresses are no longer shared); `hit` or the AK_HIT_INFO outside; switch, else, do while; a named `move`.
 * Next idea: something small and inline between `posOld` and ChkHit that has a local of up to 16 bytes and leaves no code.
 * Also excluded: loops of all forms around ChkHit or behind it, ChkHit in an `if`, a constant flag around it. The place in front of the arguments of a call is where the compiler puts such an address
 *   when the call is the last instruction of its block: look for something that sets a label right behind ChkHit() and leaves no code.
 * The table R0_func needs its line in config/symbols/cEm00.csv (main,0x3bf1a0,R0_func,ours). */
void SetAction68(cEm00 *pEm);
void SetActionCatch(cEm00 *pEm);

extern void (cEm00::*R0_func[])(); /* 0x3bf1a0, by m_Rno0: R0_act, 0x24c0f0, R0_die, R0_act */

void cEm00::Move() {
    if (bitCkTop(Sys.m_StopFlag, 1)) {
        return;
    }
    if (g_DmgManage.CkHitStop()) {
        return;
    }
    if (field_0x564 == OBJ_ID_EM3B) {
        m_Hp = m_HpMax;
    }
    m_PlayerAng = Turn_dest(*m_pPos, m_Rot.y, *Getplayer()->m_pPos, PI);
    m_PlayerAngAbs = absF(m_PlayerAng);
    m_BackAng = Turn_dest(*Getplayer()->m_pPos, Getplayer()->m_Rot.y, *m_pPos, PI);
    m_BackAngAbs = absF(m_BackAng);
    field_0x17c4 = -1;
    field_0x17c8 = 0;
    m_Flag2 &= ~FLAG2_COUNTER_HIT;
    if (ckDamage()) {
        field_0x17b0 = 15;
        if (field_0x16c4 == 6) {
            field_0x16c0 = 0.0f;
        }
        int isBlow = 1;
        if (m_pDamageTake && m_pDamageTake->getNo46() == 44) {
            isBlow = 0;
        }
        if (isBlow) {
            if (field_0x3ac & 0x100) {
                CoreSave.addGameLevelPoint(15);
            }
            switch (m_pDamageTake->getNo46()) {
            case 7:
            case 14:
            case 43:
                CoreSave.addGameLevelPoint(4);
                break;
            case 2:
            case 5:
                CoreSave.addGameLevelPoint(12);
                break;
            default:
                CoreSave.addGameLevelPoint(16);
                break;
            case 1:
            case 12:
            case 13:
            case 15:
            case 16:
            case 26:
                CoreSave.addGameLevelPoint(24);
                break;
            }
        }
        if (m_pDamageTake) {
            int stun = 0;
            switch (m_pDamageTake->getNo46()) {
            case 2:
            case 5:
            case 7:
            case 43:
                stun = 10;
                switch (field_0x564) {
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
                case OBJ_ID_EM41:
                case OBJ_ID_EM4A:
                case OBJ_ID_EM4B:
                case OBJ_ID_EM5A:
                    stun = 8;
                    break;
                case OBJ_ID_EM04:
                case OBJ_ID_EM09:
                case OBJ_ID_EM1F:
                case OBJ_ID_EM20:
                case OBJ_ID_EM21:
                case OBJ_ID_EM22:
                case OBJ_ID_EM23:
                case OBJ_ID_EM44:
                case OBJ_ID_EM4F:
                case OBJ_ID_EM50:
                case OBJ_ID_EM51:
                case OBJ_ID_EM52:
                case OBJ_ID_EM56:
                case OBJ_ID_EM5B:
                case OBJ_ID_EM60:
                case OBJ_ID_EM64:
                case OBJ_ID_EM65:
                case OBJ_ID_EM6A:
                case OBJ_ID_EM75:
                case OBJ_ID_EM76:
                case OBJ_ID_EM78:
                case OBJ_ID_EM79:
                case OBJ_ID_EM7E:
                    stun = 5;
                    break;
                }
                break;
            default:
                stun = 15;
                switch (field_0x564) {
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
                case OBJ_ID_EM41:
                case OBJ_ID_EM4A:
                case OBJ_ID_EM4B:
                case OBJ_ID_EM5A:
                    stun = 12;
                    break;
                case OBJ_ID_EM04:
                case OBJ_ID_EM09:
                case OBJ_ID_EM1F:
                case OBJ_ID_EM20:
                case OBJ_ID_EM21:
                case OBJ_ID_EM22:
                case OBJ_ID_EM23:
                case OBJ_ID_EM44:
                case OBJ_ID_EM4F:
                case OBJ_ID_EM50:
                case OBJ_ID_EM51:
                case OBJ_ID_EM52:
                case OBJ_ID_EM56:
                case OBJ_ID_EM5B:
                case OBJ_ID_EM60:
                case OBJ_ID_EM64:
                case OBJ_ID_EM65:
                case OBJ_ID_EM6A:
                case OBJ_ID_EM75:
                case OBJ_ID_EM76:
                case OBJ_ID_EM78:
                case OBJ_ID_EM79:
                case OBJ_ID_EM7E:
                    stun = 8;
                    break;
                }
                stun <<= irand() & 1;
                break;
            case 3:
                switch (field_0x564) {
                default:
                    stun = 30;
                    if (field_0x17c1) {
                        if (fRand0_1() < 0.25f) {
                            stun = 999;
                        }
                    } else {
                        if (fRand0_1() < 0.5f) {
                            stun = 999;
                        }
                    }
                    break;
                case OBJ_ID_EM04:
                case OBJ_ID_EM08:
                case OBJ_ID_EM0B:
                case OBJ_ID_EM0E:
                case OBJ_ID_EM13:
                case OBJ_ID_EM14:
                case OBJ_ID_EM15:
                case OBJ_ID_EM17:
                case OBJ_ID_EM1C:
                case OBJ_ID_EM1F:
                case OBJ_ID_EM20:
                case OBJ_ID_EM21:
                case OBJ_ID_EM22:
                case OBJ_ID_EM23:
                case OBJ_ID_EM44:
                case OBJ_ID_EM4F:
                case OBJ_ID_EM5B:
                case OBJ_ID_EM70:
                case OBJ_ID_EM71:
                case OBJ_ID_EM72:
                case OBJ_ID_EM73:
                case OBJ_ID_EM74:
                case OBJ_ID_EM75:
                case OBJ_ID_EM76:
                case OBJ_ID_EM78:
                case OBJ_ID_EM79:
                    stun = 30;
                    if (fRand0_1() < 0.25f) {
                        stun = 999;
                    }
                    break;
                case OBJ_ID_EM50:
                case OBJ_ID_EM51:
                case OBJ_ID_EM52:
                case OBJ_ID_EM56:
                case OBJ_ID_EM60:
                case OBJ_ID_EM64:
                case OBJ_ID_EM65:
                case OBJ_ID_EM6A:
                case OBJ_ID_EM7E:
                    stun = 35;
                    break;
                }
                break;
            case 44:
            case 45:
                break;
            case 52:
            case 53:
                stun = 50;
                break;
            }
            if (m_DizzyTime <= 0.0f && stun > 0) {
                if (field_0x3ac & 0x100) {
                    stun *= 3;
                }
                addStun(stun);
            }
        }
        setDamageEffect();
        if (m_pDamageTake) {
            s16 no = m_pDamageTake->field_0x44;
            int blk = m_pDamageTake->field_0x40;
            int hasSe = 1;
            if (blk == 0) {
                if (~field_0x17c4) {
                    Snd.SeCall((eSeBlk)field_0x17c4, field_0x17c8, *this, 0, 0, 0, 0);
                    if (no == 10 || no == 100) {
                        hasSe = 0;
                    }
                }
            }
            if (hasSe) {
                if (~blk) {
                    Snd.SeCall((eSeBlk)blk, no, *this, 0, 0, 0, 0);
                } else {
                    Snd.SeCall(SE_BLK_0, 10, *this, 0, 0, 0, 0);
                }
            }
        }
    }
    m_Flag &= ~FLAG_FRAME;
    m_Flag2 &= ~FLAG2_FRAME;
    m_LockOff = 0;
    if (m_Flag2 & FLAG2_LOCK_OFF) {
        m_LockOff = 1;
    }
    switch (field_0x564) {
    case OBJ_ID_EM60:
    case OBJ_ID_EM64:
    case OBJ_ID_EM65:
    case OBJ_ID_EM6A:
        m_Flag |= FLAG_SEE_PLAYER;
        break;
    }
    if (m_AttackWait) {
        m_AttackWait--;
    }
    if (field_0x16e0) {
        field_0x16e0--;
    }
    if (m_AngerTime) {
        m_AngerTime--;
    }
    if (m_Hp <= 0) {
        m_AngerTime = 0;
    }
    if (field_0x17ca) {
        field_0x17ca--;
    }
    if (m_DizzyTime > 0.0f) {
        m_DizzyTime -= m_MotionSpeed;
        if (m_DizzyTime <= 0.0f) {
            m_Stun = 0;
            m_Flag2 &= ~0x10000000;
        }
    }
    if (field_0x1714 > 0.0f) {
        field_0x1714 -= m_MotionSpeed;
    }
    if (field_0x16e4 > 0.0f) {
        field_0x16e4 -= m_MotionSpeed;
    }
    if (field_0x1720 > 0.0f) {
        field_0x1720 -= m_MotionSpeed;
    }
    if (field_0x1724 > 0.0f) {
        field_0x1724 -= m_MotionSpeed;
    }
    if (field_0x1728 > 0.0f) {
        field_0x1728 -= m_MotionSpeed;
    }
    if (field_0x17b0) {
        field_0x17b0--;
    }
    if (field_0x172c > 0.0f) {
        field_0x172c -= m_MotionSpeed;
    }
    if (field_0x1730 > 0.0f) {
        field_0x1730 -= m_MotionSpeed;
    }
    if (m_GuardTime > 0.0f) {
        m_GuardTime -= m_MotionSpeed;
    }
    if (m_NoGuardTime > 0.0f) {
        m_NoGuardTime -= m_MotionSpeed;
    }
    if (field_0x1744 > 0.0f) {
        field_0x1744 -= m_MotionSpeed;
    }
    if (m_FallTime > 0.0f) {
        m_FallTime -= m_MotionSpeed;
    }
    if (field_0x1748 > 0.0f) {
        field_0x1748 -= m_MotionSpeed;
    }
    if (field_0x174c > 0.0f) {
        field_0x174c -= m_MotionSpeed;
    }
    if (field_0x1750 > 0.0f) {
        field_0x1750 -= m_MotionSpeed;
    }
    if (field_0x1760 > 0.0f) {
        field_0x1760 -= m_MotionSpeed;
    }
    if (field_0x1764 > 0.0f) {
        field_0x1764 -= m_MotionSpeed;
    }
    if (field_0x1768 > 0.0f) {
        field_0x1768 -= m_MotionSpeed;
    }
    if (field_0x176c > 0.0f) {
        field_0x176c -= m_MotionSpeed;
    }
    if (field_0x1770 > 0.0f) {
        field_0x1770 -= m_MotionSpeed;
    }
    if (field_0x3ac & 8) {
        field_0x1754 = 10.0f;
    } else if (field_0x1754 > 0.0f) {
        field_0x1754 -= m_MotionSpeed;
    }
    if (field_0x564 == OBJ_ID_EM24) {
        if (field_0x704) {
            attachWeapon(field_0x704, 8);
        }
    }
    if (field_0x16c0 > 0.0f && field_0x16c0 != 999999.9f) {
        field_0x16c0 -= m_MotionSpeed;
    }
    if (m_Hp > 0) {
        if (field_0x564 == OBJ_ID_EM6A) {
            static f32 ang = 0.0f;
            f32 rate = 2.0f * (capVu0Sin(ang) * 0.5f + 1.0f) * m_MotionSpeed;
            ang += m_MotionSpeed * 10.0f * (PI / 180.0f);
            ang = Adjust_theta(ang);
            ScrollTexture(rate);
        } else {
            ScrollTexture(m_MotionSpeed);
        }
    } else {
        ScrollTexture(0.0f);
    }
    g_CollSolidManage.SetActive(this, true);
    m_ModelFlag &= ~MODEL_CLIP_OFF;
    if (field_0x564 == OBJ_ID_EM6A) {
        m_FadeFar = 6000;
        m_ModelFlag |= MODEL_CLIP_OFF;
    }
    clearBlows();
    field_0x434 &= 0xFFF7;
    cPlBase *pPl = Getplayer();
    field_0x1690 = ((pl00 *)pPl)->getFuturePos(3.0f);
    {
        cVec pos;
        cMatrix mtx;
        switch (field_0x564) {
        default:
            m_TgtDistSq = capVu0MagnitudeSqXZ(field_0x1690, *m_pPos);
            break;
        case OBJ_ID_EM64:
            {
            m_TgtDistSq = capVu0MagnitudeSqXZ(field_0x1690, *m_pPos);
            cParts *pParts = getParts(3);
            if (pParts) {
                m_TgtDistSq = capVu0MagnitudeSqXZ(field_0x1690, *pParts->m_pPos);
            }
            break;
        }
        case OBJ_ID_EM6A:
            MtxInitRotY(mtx, m_Rot.y);
            MtxSetTrans(mtx, *m_pPos);
            pos.x = 0.0f;
            pos.y = 0.0f;
            pos.z = 14.0f;
            pos *= mtx;
            pos.y = pPl->m_pPos->y;
            m_TgtDistSq = capVu0MagnitudeSqXZ(field_0x1690, pos);
            m_PlayerAng = Turn_dest(pos, m_Rot.y, *Getplayer()->m_pPos, PI);
            m_PlayerAngAbs = absF(m_PlayerAng);
            m_BackAng = Turn_dest(*Getplayer()->m_pPos, Getplayer()->m_Rot.y, pos, PI);
            m_BackAngAbs = absF(m_BackAng);
            break;
        }
        field_0x258 &= 0x7FFFFFFF;
        if (field_0x3ac & 0x424) {
            field_0x258 |= 0x80000000;
        }
        m_ModelFlag &= ~MODEL_40000;
        if (field_0x564 == OBJ_ID_EM64) {
            m_ModelFlag |= MODEL_40000;
        }
        (this->*R0_func[m_Rno0])();
        if (m_pDamageTake) {
            if (field_0x1770 != 0.0f) {
                m_pDamageTake->SetDamageCollActive(m_DamageTakeColl[0], false);
                m_pDamageTake->SetDamageCollActive(m_DamageTakeColl[1], false);
            } else {
                m_pDamageTake->SetDamageCollActive(m_DamageTakeColl[0], true);
                m_pDamageTake->SetDamageCollActive(m_DamageTakeColl[1], true);
            }
        }
        if (field_0x16f8) {
            field_0x16f8--;
            m_Flag |= 0x1000;
        }
        if ((field_0x3ac & 4) || (m_Flag & 0x20) || !isSeenOrMoving() || (m_Flag & 0x8000) || (m_Flag & 0x30000)) {
            field_0x258 |= 0x80000000;
        }
        if (!(m_Rno0 == 2 && m_Rno1 == 2)) {
            SetSeqEffect();
        }
        m_ModelFlag &= ~MODEL_NO_CLIP_OUT;
        if (!(m_Rno0 == 2 && m_Rno1 == 2)) {
            if (!(m_Flag & 0x08000000)) {
                if (field_0x1868) {
                    if ((m_Flag & 0x8000) && m_TgtDistSq > 900.0f) {
                        if (m_Color.w > 1.0f) {
                            m_Color.w = 1.0f;
                        }
                        m_Color.w -= 0.1f;
                        m_ModelFlag |= MODEL_FADE;
                        if (m_Color.w <= 0.15f) {
                            m_Color.w = 0.0f;
                            m_ModelFlag |= MODEL_NO_CLIP_OUT;
                            m_ModelFlag &= ~MODEL_FADE;
                        }
                    } else {
                        m_Color.w += 0.1f;
                        if (m_Color.w >= 1.0f) {
                            m_Color.w = 1.0f;
                            m_ModelFlag &= ~MODEL_FADE;
                        } else {
                            m_ModelFlag |= MODEL_FADE;
                        }
                    }
                } else {
                    m_Color.w += 0.1f;
                    if (m_Color.w >= 1.0f) {
                        m_Color.w = 1.0f;
                        m_ModelFlag &= ~MODEL_FADE;
                    } else {
                        m_ModelFlag |= MODEL_FADE;
                    }
                }
            }
        }
        if (field_0x623) {
            m_ModelFlag |= MODEL_NO_CLIP_OUT;
        }
        if ((m_Flag & 0x8000) && field_0x1868) {
            if (isSeenOrMoving() && m_Color.w > 0.0f) {
                sinkOnSlope();
                calcParts();
                m_IK.InverseKinematics(this);
                calcWorldParts();
                moveCloth();
            }
            moveDizzyEffect();
            moveDarkEffect();
            func_00268DC8();
            dispNose();
            moveNeck();
            moveEm64Look();
            turnPartsToPlayer();
        } else {
            moveShake();
            moveEm51Texture();
            moveTexture();
            moveSlopeAng();
            sinkOnSlope();
            if (isSeenOrMoving() || field_0x1868 == 0) {
                calcParts();
                m_IK.InverseKinematics(this);
                calcWorldParts();
                moveCloth();
            }
            moveDizzyEffect();
            moveDarkEffect();
            moveAngerEffect();
            func_00268DC8();
            dispNose();
            moveNeck();
            moveEm64Look();
            moveEm22Swell();
            moveLostHead();
            moveSwing();
            moveHang();
            turnPartsToPlayer();
        }
        func_00273748();
        cVec posOld;
        posOld = *m_pPos;
        m_FloorAttr = 0;
        field_0x480.x = 0.0f;
        field_0x480.y = 1.0f;
        field_0x480.z = 0.0f;
        g_CollSolidManage.ChkHit(this);
        if (field_0x564 != OBJ_ID_EM6A) {
            if (!(m_Flag & 0x20000)) {
                cVec hit;
                AK_HIT_INFO *pInfo;
                if (ChkCollScrWall(*this, field_0x16cc, &hit, field_0x3ac & 4 ? 0x124 : 0, &pInfo, 0, 0)) {
                    m_pPos->x = hit.x;
                    m_pPos->z = hit.z;
                }
            }
            if (!(m_Flag & 0x10000)) {
                cVec hit;
                AK_HIT_INFO *pInfo;
                f32 ground;
                if (ChkCollScrGround(*this, 10.0f, &hit, &field_0x480, &pInfo)) {
                    ground = hit.y;
                    m_FloorAttr = pInfo->m_Material;
                } else {
                    ground = m_pPos->y - 10.0f;
                    field_0x480.x = 0.0f;
                    field_0x480.y = 1.0f;
                    field_0x480.z = 0.0f;
                }
                field_0x1710 -= field_0x170c * m_MotionSpeed;
                if (field_0x1710 < -1.0f) {
                    field_0x1710 = -1.0f;
                }
                m_Flag &= ~0x4000000;
                m_pPos->y += field_0x1710 * m_MotionSpeed;
                if (m_pPos->y < ground) {
                    m_pPos->y = ground;
                    field_0x1710 = 0.0f;
                    m_Flag |= 0x4000000;
                }
            }
        }
        field_0x550 = *m_pPos - posOld;
    }
    ckWaterSplash();
    m_PosOld = *m_pPos;
    if (m_Rno0 != 2) {
        if (m_pPos->y < Getplayer()->m_pPos->y - 50.0f) {
            m_Hp = 0;
            m_Rno0 = 2;
            m_Rno1 = 2;
            m_Rno2 = 0;
            m_Rno3 = 1;
        }
    }
    if (field_0x3ac & 0x800) {
        g_EmManage.func_00292F70(*m_pPos);
    }
    if (m_Flag & 2) {
        g_EmManage.setTimer53a();
    }
    if ((isDizzy() && m_Hp > 0 && !(field_0x3ac & 12)) || (m_Flag & 0x40000)) {
        switch (field_0x564) {
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
            if (m_Hp < 6) {
                SetAction68(this);
            } else {
                SetActionCatch(this);
            }
            break;
        case OBJ_ID_EM00:
        case OBJ_ID_EM01:
        case OBJ_ID_EM02:
        case OBJ_ID_EM03:
        case OBJ_ID_EM04:
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM09:
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM13:
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
        case OBJ_ID_EM16:
        case OBJ_ID_EM17:
        case OBJ_ID_EM18:
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM1F:
        case OBJ_ID_EM24:
        case OBJ_ID_EM25:
        case OBJ_ID_EM26:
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
        case OBJ_ID_EM3B:
        case OBJ_ID_EM40:
        case OBJ_ID_EM42:
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4A:
        case OBJ_ID_EM4B:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4D:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
        case OBJ_ID_EM5B:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            SetActionCatch(this);
            break;
        case OBJ_ID_EM23:
        case OBJ_ID_EM41:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM56:
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
        case OBJ_ID_EM6A:
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
        case OBJ_ID_EM7E:
            if (!(m_Flag & FLAG_ARMOR)) {
                SetActionCatch(this);
            }
            break;
        }
    } else {
        field_0x620 = 0;
    }
    if (field_0x16c4 == 16 && field_0x16c0 > 0.0f) {
        g_EmManage.m_Wait540 = 10;
    }
    if ((m_Flag2 & 0x20000000) && m_Hp > 0) {
        if (field_0x186c > 0) {
            field_0x186c--;
        } else if (irand() & 1) {
            Snd.SeCall(SE_BLK_EM, 30, *this, 0, 0, 0, 0);
            field_0x186c = 40;
        } else {
            Snd.SeCall(SE_BLK_EM, 31, *this, 0, 0, 0, 0);
            field_0x186c = 20;
        }
    }
    if (m_Flag & 0x1000000) {
        if (capVu0LengthSq(*Getplayer()->getPos() - *getLockOnPos()) < 64.0f) {
            if (Dest_ck(*Getplayer()->getPos(), Getplayer()->getRot()->y, *getLockOnPos(), 75.0f * (PI / 180.0f))) {
                g_ActBtn.set((eScePriority)3, (eActType)27, (eActBtnType)18, 0, 0, (eActFunc)0);
            }
        }
    }
}
