/* ckDamage of cEm00 (0x20a178, 10,576 bytes): the first whole version, 71%, 2378 of 2644 instructions; the flow is complete, not yet tuned.
 * Right already: everything up to the kinds with a function of their own (OBJ_ID_EM75, 23, 6A), but for `isAnger` (the game copies the 1 of `case 1:`, `daddu s2,s0; movn`).
 * The numbers 30 to 40 and 28, 29, 39, 44 are a row of `if`, as in ckDamageEm23; the number is in a0 and the kind in a1 (ours a1, a0).
 * Open: (1) the 266 instructions that are missing are the ends `setRno(..); return 1;` that the game keeps apart (`sb` four times and `b`) and ours joins: another `return` for some of them, or the constant 1 of another variable;
 * (2) `case 22 && m_Rno2 < 4` with m_Hp <= 0 jumps to the copy in the later block (state 22, 0 or die 4);
 * (3) the block that breaks the guard stands twice, its matrix at sp+0x10 and sp+0x00, its place at sp+0x50 and sp+0x40: an inline function called twice, the frame is 16 bytes larger than ours;
 * (4) the arms with KBIG (0F 10 11 26 70 to 74) of the last switch.
 * process/tools/em_view.py prints this file in a third of its length. */
int cEm00::ckDamage() {
    pl00 *pPl = (pl00 *)Getplayer();

    if (field_0x770 > 0.0f && m_Hp > 0) {
        field_0x1718 -= m_MotionSpeed;
        if (field_0x1718 <= 0.0f) {
            field_0x1718 = 15.0f;
            Snd.SeCall(SE_BLK_EM, 42, *this, 0, 0, 0, 0);
        }
        field_0x770 -= m_MotionSpeed;
        if (field_0x770 <= 0.0f) {
            m_Hp = 0;
            m_Flag2 |= 0x100000;
            m_MutekiTime = 30.0f;
            setRno(this, 2, 2, 0, 0);
            return 1;
        }
    }
    if (field_0x564 == OBJ_ID_EM1F && (m_Flag2 & 0x100000) && m_Hp > 0) {
        if (g_EmManage.field_0x590 && g_EmManage.field_0x590->m_Hp <= 0) {
            m_Hp = 0;
            m_MutekiTime = 30.0f;
            setRno(this, 2, 2, 0, 0);
            return 1;
        }
    }
    if (!m_pDamageTake) {
        return 0;
    }
    if (!flagTest(m_pDamageTake->m_TakeFlag, 0)) {
        return 0;
    }
    if (m_MutekiTime > 0.0f) {
        return 0;
    }
    if (!(field_0x3ac & 8) && m_pDamageTake->getNo46() == 43) {
        return 0;
    }
    if (field_0x17ca) {
        field_0x3ac &= ~0x100;
    }
    if ((m_Flag & 0x40000) || m_NoGuardTime > 0.0f || m_FallTime > 0.0f) {
        field_0x3ac |= 0x100;
        m_Flag2 |= 0x8000;
    }
    field_0x17ca = 10;
    cGameObj *pHitObj = m_pDamageTake->m_pHitObj;
    switch (m_pDamageTake->getNo46()) {
    case 46:
        if (m_Hp <= 0) {
            return 0;
        }
    case 47:
        if (m_Flag & 0x1000) {
            return 0;
        }
        break;
    }
    f32 heat;
    switch (m_pDamageTake->getNo46()) {
    case 7:
    case 14:
        heat = 0.8f;
        break;
    case 44:
        heat = 0.6f;
        break;
    case 43:
        heat = 0.4f;
        break;
    case 2:
    case 5:
    case 6:
        heat = 1.5f;
        break;
    case 8:
    case 10:
    case 11:
    case 16:
    case 17:
    case 18:
    case 19:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
        heat = 2.0f;
        break;
    case 1:
    case 3:
    case 4:
    case 9:
    case 12:
    case 13:
    case 15:
    case 20:
    case 28:
    case 29:
    case 39:
    case 85:
        heat = 3.0f;
        break;
    default:
        heat = 0.0f;
        break;
    }
    if (m_Hp <= 0) {
        heat = 0.0f;
    }
    if (heat > 0.0f) {
        g_HeatSys.AddHeatGage(heat, 0);
        if (field_0x3ac & 0x100) {
            if (CoreSave.getGameLevel() == 5) {
                g_HeatSys.AddHeatGage(1.0f, 0);
            } else {
                g_HeatSys.AddHeatGage(4.0f, 0);
            }
        }
    }
    m_HpOld = m_Hp;
    int damage = m_pDamageTake->m_Damage;
    if (m_pDamageTake->getNo46() == 84) {
        m_Hp = 0;
    }
    if (field_0x3ac & 0x100) {
        switch (m_pDamageTake->getNo46()) {
        case 28:
        case 29:
        case 30:
        case 31:
        case 32:
        case 33:
        case 34:
        case 35:
        case 36:
        case 37:
        case 38:
        case 39:
        case 41:
        case 42:
        case 46:
        case 47:
        case 48:
        case 49:
        case 82:
        case 85:
            break;
        default:
            damage *= 2;
            break;
        }
        m_Flag &= ~FLAG_ARMOR;
    }
    int noHeat = 0;
    switch (m_pDamageTake->getNo46()) {
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 41:
    case 42:
    case 46:
    case 47:
    case 48:
    case 49:
    case 82:
    case 85:
        noHeat = 1;
        break;
    }
    decHp(damage, pHitObj, 0, noHeat);
    field_0x17a4 += damage;
    field_0x17a8 += damage;
    field_0x17b4 = damage;
    if (field_0x564 == OBJ_ID_EM18 && Sys.m_RoomNo == 1 && m_Hp <= 0) {
        m_Hp = 1;
    }
    if (m_pDamageTake->getNo46() == 44 || m_pDamageTake->getNo46() == 36) {
        if (m_Hp <= 0) {
            m_Hp = 1;
        }
        m_Stun = 0;
        m_DizzyTime = 0.0f;
        field_0x17a8 = 0;
    }
    field_0x1940 = -0.05f;
    switch (field_0x564) {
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
    case OBJ_ID_EM60:
    case OBJ_ID_EM78:
    case OBJ_ID_EM79:
        field_0x17c4 = SE_BLK_EM;
        field_0x17c8 = 42;
        break;
    }
    m_MutekiTime = 3.0f;
    switch (m_pDamageTake->getNo46()) {
    case 13:
    case 15:
    case 26:
    case 27:
        m_MutekiTime = 10.0f;
        break;
    case 28:
    case 29:
    case 39:
    case 46:
    case 47:
    case 48:
    case 82:
    case 85:
        m_MutekiTime = 15.0f;
        break;
    }
    setAttackWait(0, 0);
    if (m_HpOld > 0) {
        switch (field_0x564) {
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            break;
        default: {
            int isAnger = 0;
            switch (field_0x17bd) {
            case 0:
                break;
            case 1:
                if (CoreSave.getGameLevel() >= 3) {
                    isAnger = 1;
                } else {
                    isAnger = 0;
                }
                break;
            case 2:
                if (CoreSave.getGameLevel() >= 2) {
                    isAnger = 1;
                } else {
                    isAnger = 0;
                }
                break;
            }
            if (isAnger) {
                if (m_AngerTime <= 0) {
                    field_0x16e8 += 5;
                    if (damage >= 10) {
                        field_0x16e8 += 15;
                    }
                }
                startAnger(0);
            }
            break;
        }
        }
    }
    switch (field_0x564) {
    case OBJ_ID_EM75:
    case OBJ_ID_EM76:
        return ckDamageEm75();
    case OBJ_ID_EM23:
        return ckDamageEm23();
    case OBJ_ID_EM6A:
        return ckDamageEm6a();
    }
    if (m_pDamageTake->getNo46() == 30) {
        if ((m_Flag2 & 0x100000) && m_Hp <= 0) {
            setRno(this, 2, 2, 0, 0);
            return 1;
        }
        setRno(this, 1, 5, 0, 0);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 31) {
        setRno(this, 1, 11, 0, 0);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 33 || m_pDamageTake->getNo46() == 84) {
        if (!(m_Rno0 == 1 && m_Rno1 == 22) || m_Rno2 >= 4) {
            if (m_pDamageTake->getNo46() == 84) {
                m_Hp = 0;
                setRno(this, 1, 19, 0, 1);
                return 1;
            }
            setRno(this, 1, 19, 0, 0);
            return 1;
        }
        if (m_Hp <= 0) {
            setRno(this, 2, 4, 0, 0);
            return 1;
        }
        setRno(this, 1, 22, 0, 0);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 32) {
        if (!(m_Rno0 == 1 && m_Rno1 == 22) || m_Rno2 >= 4) {
            setRno(this, 1, 11, 0, 1);
            return 1;
        }
        if (m_Hp <= 0) {
            setRno(this, 2, 4, 0, 0);
            return 1;
        }
        setRno(this, 1, 22, 0, 0);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 34) {
        switch (field_0x564) {
        case OBJ_ID_EM15:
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
            setHp(m_HpOld);
            m_MutekiTime = 5.0f;
            field_0x3ac &= ~0x100;
            field_0x17c4 = SE_BLK_0;
            field_0x17c8 = 124;
            return 1;
        }
        if ((m_Rno0 == 1 && m_Rno1 == 22) && m_Rno2 < 4) {
            setHp(m_HpOld);
            m_MutekiTime = 5.0f;
            field_0x17c4 = -1;
            field_0x17c8 = 0;
            return 0;
        }
        setRno(this, 1, 21, 0, 0);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 35) {
        switch (field_0x564) {
        default:
            if ((m_Rno0 == 1 && m_Rno1 == 8)) {
                setRno(this, 1, 8, 0, 5);
            } else {
                setRno(this, 1, 8, 0, 6);
            }
            break;
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
            if (irand() & 1) {
                setRno(this, 1, 0, 0, 1);
            } else {
                setRno(this, 1, 1, 0, 1);
            }
            break;
        }
        return 1;
    }
    if (m_pDamageTake->getNo46() == 37) {
        if ((m_Rno0 == 1 && m_Rno1 == 22)) {
            setHp(m_HpOld);
            m_MutekiTime = 5.0f;
            field_0x17c4 = -1;
            field_0x17c8 = 0;
            return 0;
        }
        field_0x3ac &= ~0x100;
        if (field_0x17c1 == 0) {
            setHp(0);
        }
        if (m_Hp > 0) {
            setRno(this, 1, 11, 0, 1);
            return 1;
        }
        if (m_Flag2 & 0x100000) {
            setRno(this, 2, 2, 0, 0);
            return 1;
        }
        if (field_0x17c1 == 0) {
            setHp(0);
        }
        if (canLostHead() && m_Hp <= 0) {
            setHp(0);
            setRno(this, 1, 12, 0, 0);
            return 1;
        }
        setRno(this, 1, 3, 0, 0);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 38) {
        setRno(this, 1, 11, 0, 1);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 40) {
        addStun(999);
        if (m_Hp <= 0) {
            if (m_HpOld < 2) {
                setRno(this, 1, 3, 0, 0);
                return 1;
            }
            m_Hp = 1;
        }
        switch (field_0x564) {
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            ckStun();
            if (isDizzy()) {
                setDizzy();
            } else {
                setRno(this, 1, 8, 0, 5);
            }
            break;
        default:
            setRno(this, 1, 1, 0, 1);
            break;
        }
        return 1;
    }
    if (m_pDamageTake->getNo46() == 28) {
        m_MutekiTime = 15.0f;
        if ((m_Flag2 & 0x100000) && m_Hp <= 0) {
            setRno(this, 2, 2, 0, 0);
            return 1;
        }
        if (field_0x564 == OBJ_ID_EM65) {
            m_MutekiTime = 45.0f;
            setRno(this, 1, 4, 0, 0);
            return 1;
        }
        setRno(this, 1, 8, 0, 2);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 29) {
        setRno(this, 1, 4, 0, 0);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 39) {
        setRno(this, 1, 3, 0, 0);
        return 1;
    }
    if (m_pDamageTake->getNo46() == 44 || m_pDamageTake->getNo46() == 36) {
        m_MutekiTime = 3.0f;
        field_0x17a4 = 0;
        switch (field_0x564) {
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            setRno(this, 1, 8, 0, 5);
            break;
        default:
            if (irand() & 1) {
                setRno(this, 1, 0, 0, 1);
            } else {
                setRno(this, 1, 1, 0, 1);
            }
            break;
        }
        return 1;
    }
    if (m_Flag2 & 0x80000) {
        setRno(this, 1, 35, 0, 0);
        return 1;
    }
    if (m_Flag & FLAG_GUARD) {
        if (g_HeatSys.m_HeatMode || pPl->func_0012C748()) {
            Snd.SeCall(SE_BLK_0, 1, *this, 0, 0, 0, 0);
            m_NoGuardTime = 60.0f;
            cParts *pParts = getParts(4);
            if (pParts) {
                cMatrix mtx;
                MtxInitRotY(mtx, m_Rot.y);
                cVec pos;
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.2f;
                pos *= mtx;
                pos += *pParts->m_pPos;
                SetEffectPos((eEffDataType)0, (eEffId)76, 0, pos, 1.0f, -1);
            }
            CoreSave.addGameLevelPoint(100);
            setRno(this, 1, 18, 0, 0);
            return 1;
        }
        switch (m_pDamageTake->getNo46()) {
        default: {
            if (pHitObj) {
                f32 ang = Turn_dest(*m_pPos, m_Rot.y, *pHitObj->m_pPos, PI);
                ang = absF(ang);
                if (ang > PI / 2.0f)
                break;
            }
            if (m_PlayerAngAbs < PI / 2.0f) {
                if (m_Flag2 & FLAG2_COUNTER) {
                    setHp(m_HpOld);
                    m_Flag2 |= FLAG2_COUNTER_HIT;
                } else if (m_GuardTime > 0.0f) {
                    if (func_0020CAC8(1) == 0) {
                        if (CoreSave.getGameLevel() >= 3 && fRand0_1() <= 0.5f) {
                            m_GuardTime = 0.0f;
                        }
                        setHp(m_HpOld);
                        setGuard(1);
                        field_0x17c4 = -1;
                        field_0x17c8 = 0;
                        m_HitCount = irand() % 3;
                    }
                    return 0;
                } else {
                    setHp(m_HpOld);
                    setRno(this, 0, ACT_GUARD_HIT, 0, 0);
                }
                return 1;
            }
            break;
        }
        case 9:
        case 28:
        case 48:
        case 82:
            setRno(this, 1, 8, 0, 2);
            return 1;
        case 85:
            setRno(this, 1, 3, 0, 2);
            return 1;
        case 3:
        case 4:
        case 45:
        case 50:
        case 52:
            {
            Snd.SeCall(SE_BLK_0, 1, *this, 0, 0, 0, 0);
            m_NoGuardTime = 60.0f;
            cParts *pParts = getParts(4);
            if (pParts) {
                cMatrix mtx;
                MtxInitRotY(mtx, m_Rot.y);
                cVec pos;
                pos.x = 0.0f;
                pos.y = 0.0f;
                pos.z = 0.2f;
                pos *= mtx;
                pos += *pParts->m_pPos;
                SetEffectPos((eEffDataType)0, (eEffId)76, 0, pos, 1.0f, -1);
            }
            CoreSave.addGameLevelPoint(100);
            setRno(this, 1, 18, 0, 0);
            return 1;
        }
        case 51:
        case 53:
            switch (field_0x564) {
            case OBJ_ID_EM0F:
            case OBJ_ID_EM10:
            case OBJ_ID_EM11:
            setRno(this, 1, 4, 0, 0);
            return 1;
            default:
            setRno(this, 1, 3, 0, 0);
            return 1;
            }
        }
    }
    if ((m_Flag & FLAG_ARMOR) && m_Hp > 0 && !g_HeatSys.m_HeatMode) {
        startShake();
        return 1;
    }
    if ((m_Rno0 == 1 && m_Rno1 == 22) && m_Rno2 < 4) {
        switch (m_pDamageTake->getNo46()) {
        case 8:
        case 9:
        case 10:
        case 11:
        case 28:
        case 48:
        case 82:
            setRno(this, 1, 8, 0, 0);
            return 1;
        default: {
            if (m_Hp <= 0) {
                setRno(this, 2, 4, 0, 0);
                return 1;
            }
            int max;
            switch (CoreSave.getGameLevel()) {
            case 1:
            default:
                max = 15;
                break;
            case 2:
                max = 10;
                break;
            case 3:
            case 4:
            case 5:
                max = 5;
                break;
            }
            switch (field_0x564) {
            case OBJ_ID_EM11:
            case OBJ_ID_EM70:
            case OBJ_ID_EM71:
            case OBJ_ID_EM72:
            case OBJ_ID_EM73:
            case OBJ_ID_EM74:
                if (max < field_0x1866 && (irand() & 1)) {
                    setRno(this, 1, 22, 4, 0);
                    field_0x1866 = 0;
                    return 1;
                }
                break;
            }
            setRno(this, 1, 22, 0, 0);
            return 1;
        }
        }
    }
    if ((field_0x3ac & 8) || (m_pDamageTake->getNo46() == 43 && field_0x1754 > 0.0f)) {
        int isRecover = 0;
        int max;
        switch (CoreSave.getGameLevel()) {
        default:
            max = 15;
            break;
        case 2:
            max = 10;
            break;
        case 3:
        case 4:
            max = 5;
            break;
        case 5:
            max = 3;
            break;
        }
        switch (field_0x564) {
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
        case OBJ_ID_EM23:
            max >>= 1;
            break;
        }
        if (m_pDamageTake->getNo46() == 43) {
            m_Stun = 0;
            if (field_0x1866 >= max) {
                isRecover = irand() & 1;
            }
        } else {
            switch (field_0x564) {
            default:
                isRecover = (irand() & 7) == 0;
                break;
            case OBJ_ID_EM04:
            case OBJ_ID_EM05:
            case OBJ_ID_EM06:
            case OBJ_ID_EM07:
            case OBJ_ID_EM08:
            case OBJ_ID_EM09:
            case OBJ_ID_EM0B:
            case OBJ_ID_EM0C:
            case OBJ_ID_EM0D:
            case OBJ_ID_EM10:
            case OBJ_ID_EM11:
            case OBJ_ID_EM13:
            case OBJ_ID_EM17:
            case OBJ_ID_EM1C:
            case OBJ_ID_EM1F:
            case OBJ_ID_EM24:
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
            case OBJ_ID_EM41:
            case OBJ_ID_EM4A:
            case OBJ_ID_EM4B:
            case OBJ_ID_EM4F:
            case OBJ_ID_EM50:
            case OBJ_ID_EM51:
            case OBJ_ID_EM52:
            case OBJ_ID_EM56:
            case OBJ_ID_EM5A:
            case OBJ_ID_EM5B:
            case OBJ_ID_EM60:
            case OBJ_ID_EM64:
            case OBJ_ID_EM65:
            case OBJ_ID_EM75:
            case OBJ_ID_EM76:
            case OBJ_ID_EM78:
            case OBJ_ID_EM79:
            case OBJ_ID_EM7E:
                isRecover = (irand() & 1) == 0;
                break;
            }
        }
        if (CoreSave.getGameLevel() >= 3) {
            if (irand() % 3 == 0) {
                isRecover = 1;
            }
        }
        if (g_HeatSys.m_HeatMode) {
            isRecover = 0;
        }
        if (isRecover && m_HpOld > 0 && !isDizzy()) {
            field_0x1866 = 0;
            setHp(m_HpOld);
            m_MutekiTime = 5.0f;
            field_0x17c4 = -1;
            field_0x17c8 = 0;
            setRno(this, 1, 20, 0, 0);
            return 1;
        }
        if ((m_Flag2 & 0x100000) && m_Hp <= 0) {
            setRno(this, 2, 2, 0, 0);
            return 1;
        }
        switch (m_pDamageTake->getNo46()) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 25:
        case 42:
        case 44:
        case 45:
        case 46:
            if (m_Hp <= 0) {
                setRno(this, 1, 19, 0, 0);
                return 1;
            }
            startShake();
            return 1;
        case 50:
        case 52:
        case 54:
            setRno(this, 1, 19, 0, 0);
            return 1;
        case 18:
        case 21:
        case 23:
        case 27:
            if (!(m_Rno0 == 1 && m_Rno1 == 7) || !(field_0x3ac & 4)) {
                setRno(this, 1, 7, 0, 0);
                return 1;
            }
            return 1;
        case 17:
        case 22:
        case 24:
            if (!(m_Rno0 == 1 && m_Rno1 == 7) || !(field_0x3ac & 4)) {
                setRno(this, 1, 7, 0, 1);
                return 1;
            }
            return 1;
        case 19:
        case 83:
            setRno(this, 1, 10, 0, 0);
            return 1;
        case 84:
            m_Hp = 0;
            setRno(this, 1, 19, 0, 1);
            return 1;
        case 20:
            setRno(this, 1, 10, 0, 1);
            return 1;
        case 43:
            setRno(this, 1, 19, 0, 0);
            return 1;
        case 8:
        case 10:
            switch (field_0x564) {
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
            case OBJ_ID_EM60:
            case OBJ_ID_EM64:
            case OBJ_ID_EM65:
            case OBJ_ID_EM78:
            case OBJ_ID_EM79:
                if (m_Hp > 0) {
                    startShake();
                    return 1;
                }
                setRno(this, 1, 19, 0, 0);
                return 1;
            }
            break;
        }
    }
    if (m_Flag & 0x4000) {
        setHp(m_HpOld);
        switch (m_pDamageTake->getNo46()) {
        case 48:
        case 82:
            setRno(this, 1, 16, 0, 0);
            return 1;
        }
        return 1;
    }
    if (m_Hp <= 0 && (m_Flag2 & 0x100000)) {
        setRno(this, 2, 2, 0, 0);
        return 1;
    }
    if (m_Flag2 & 0x40) {
        setRno(this, 1, 24, 0, 0);
        return 1;
    }
    if ((field_0x3ac & 0x24) || (m_Flag & 0x20)) {
        switch (m_pDamageTake->getNo46()) {
        default:
            if (func_0020DA18()) {
                return 1;
            }
        case 28:
        case 48:
        case 54:
        case 82:
            break;
        }
        switch (m_pDamageTake->getNo46()) {
        default:
        setRno(this, 1, 8, 0, 1);
        return 1;
        case 18:
        case 21:
        case 23:
        case 27:
            if (!(m_Rno0 == 1 && m_Rno1 == 7) || !(field_0x3ac & 4)) {
                setRno(this, 1, 7, 0, 0);
                return 1;
            }
            return 1;
        case 17:
        case 22:
        case 24:
            if (!(m_Rno0 == 1 && m_Rno1 == 7) || !(field_0x3ac & 4)) {
                setRno(this, 1, 7, 0, 1);
                return 1;
            }
            return 1;
        case 8:
            setRno(this, 1, 8, 0, 0);
            return 1;
        case 10:
        case 11:
            setRno(this, 1, 8, 0, 3);
            return 1;
        case 9:
        case 28:
        case 48:
        case 82:
            setRno(this, 1, 8, 0, 2);
            return 1;
        case 1:
        case 6:
        case 12:
        case 14:
        case 15:
        case 16:
        case 25:
        case 26:
        case 42:
        case 47:
        case 51:
        case 53:
            setRno(this, 1, 3, 0, 0);
            return 1;
        case 19:
        case 83:
            setRno(this, 1, 10, 0, 0);
            return 1;
        case 84:
            m_Hp = 0;
            setRno(this, 1, 19, 0, 0);
            return 1;
        case 20:
            setRno(this, 1, 10, 0, 1);
            return 1;
        case 85:
            setRno(this, 1, 3, 0, 2);
            return 1;
        }
    }
    if (m_Hp <= 0 || m_HpOld <= 0) {
        switch (m_pDamageTake->getNo46()) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 44:
        case 45:
        case 46:
            if (field_0x3ac & 8) {
                setRno(this, 2, 1, 0, 0);
                return 1;
            }
            setRno(this, 2, 0, 0, 0);
            return 1;
        case 18:
        case 21:
        case 23:
        case 27:
            if (!(m_Rno0 == 1 && m_Rno1 == 7) || !(field_0x3ac & 4)) {
                setRno(this, 1, 7, 0, 0);
                return 1;
            }
            return 1;
        case 17:
        case 22:
        case 24:
            if (!(m_Rno0 == 1 && m_Rno1 == 7) || !(field_0x3ac & 4)) {
                setRno(this, 1, 7, 0, 1);
                return 1;
            }
            return 1;
        default:
        setRno(this, 1, 3, 0, 0);
        return 1;
        case 8:
            setRno(this, 1, 8, 0, 0);
            return 1;
        case 9:
        case 28:
        case 48:
        case 82:
            setRno(this, 1, 8, 0, 2);
            return 1;
        case 10:
        case 11:
            setRno(this, 1, 8, 0, 3);
            return 1;
        case 51:
        case 53:
            setRno(this, 1, 3, 0, 0);
            return 1;
        case 19:
        case 83:
            setRno(this, 1, 10, 0, 0);
            return 1;
        case 84:
            m_Hp = 0;
            setRno(this, 1, 19, 0, 0);
            return 1;
        case 20:
            setRno(this, 1, 10, 0, 1);
            return 1;
        case 85:
            setRno(this, 1, 3, 0, 2);
            return 1;
        }
    }
    if (func_0020D138()) {
        return 1;
    }
    if (func_0020CAC8(0)) {
        return 1;
    }
    if (func_0020D398()) {
        return 1;
    }
    if (ckDodge()) {
        return 1;
    }
    if (ckGuardByHits()) {
        return 1;
    }
    switch (m_pDamageTake->getNo46()) {
    default:
        if (ckHitBackWall()) {
            return 1;
        }
        if (isDizzy() || (field_0x3ac & 0x100)) {
            switch (field_0x564) {
            case OBJ_ID_EM0F:
            case OBJ_ID_EM10:
            case OBJ_ID_EM11:
            case OBJ_ID_EM26:
            case OBJ_ID_EM70:
            case OBJ_ID_EM71:
            case OBJ_ID_EM72:
            case OBJ_ID_EM73:
            case OBJ_ID_EM74:
                setRno(this, 1, 8, 0, 4);
                break;
            default:
                setRno(this, 1, 1, 0, 0);
                break;
            }
        } else {
            switch (field_0x564) {
            case OBJ_ID_EM0F:
            case OBJ_ID_EM10:
            case OBJ_ID_EM11:
            case OBJ_ID_EM26:
            case OBJ_ID_EM70:
            case OBJ_ID_EM71:
            case OBJ_ID_EM72:
            case OBJ_ID_EM73:
            case OBJ_ID_EM74:
                setRno(this, 1, 8, 0, 4);
                break;
            default:
                switch (m_pDamageTake->getNo46()) {
                case 2:
                case 3:
                case 4:
                case 5:
                    setRno(this, 1, 1, 0, 0);
                    break;
                default:
                    setRno(this, 1, 0, 0, 0);
                    break;
                }
                break;
            }
        }
        return 1;
    case 44:
        if (irand() & 1) {
            setRno(this, 1, 0, 0, 1);
        } else {
            setRno(this, 1, 1, 0, 1);
        }
        return 1;
    case 17:
    case 18:
    case 21:
    case 22:
        {
        if (ckHitBackWall()) {
            return 1;
        }
        int isStrong = 0;
        if (isDizzy() || (field_0x3ac & 0x100)) {
            isStrong = 1;
        }
        switch (field_0x564) {
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            isStrong = 1;
        default:
            if (isStrong) {
                switch (m_pDamageTake->getNo46()) {
                default:
                    if (!(m_Rno0 == 1 && m_Rno1 == 7) || !(field_0x3ac & 4)) {
                        setRno(this, 1, 7, 0, 0);
                        return 1;
                    }
                    return 1;
                case 17:
                case 22:
                    if (!(m_Rno0 == 1 && m_Rno1 == 7) || !(field_0x3ac & 4)) {
                        setRno(this, 1, 7, 0, 1);
                        return 1;
                    }
                    return 1;
                }
            }
            switch (m_pDamageTake->getNo46()) {
            case 17:
            case 18:
                setRno(this, 1, 1, 0, 0);
                return 1;
            default:
            case 21:
                setRno(this, 1, 2, 0, 0);
                return 1;
            case 22:
                setRno(this, 1, 2, 0, 1);
                return 1;
            }
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
        setRno(this, 1, 0, 0, 0);
        return 1;
        }
    }
    case 23:
    case 24:
    case 27:
        {
        if (ckHitBackWall()) {
            return 1;
        }
        int isStrong = 0;
        if (isDizzy() || (field_0x3ac & 0x100)) {
            isStrong = 1;
        }
        switch (field_0x564) {
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            isStrong = 1;
        default:
            if (field_0x17c1 == 0) {
                if (CoreSave.getGameLevel() <= 4) {
                    isStrong = 1;
                }
            }
            if (isStrong) {
                switch (m_pDamageTake->getNo46()) {
                default:
                    if (!(m_Rno0 == 1 && m_Rno1 == 7) || !(field_0x3ac & 4)) {
                        setRno(this, 1, 7, 0, 0);
                        return 1;
                    }
                    return 1;
                case 24:
                    if (!(m_Rno0 == 1 && m_Rno1 == 7) || !(field_0x3ac & 4)) {
                        setRno(this, 1, 7, 0, 1);
                        return 1;
                    }
                    return 1;
                }
            }
            switch (m_pDamageTake->getNo46()) {
            case 23:
            case 27:
                setRno(this, 1, 2, 0, 0);
                return 1;
            default:
            case 24:
                setRno(this, 1, 2, 0, 1);
                return 1;
            }
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
        setRno(this, 1, 0, 0, 0);
        return 1;
        }
    }
    case 1:
    case 6:
    case 14:
    case 16:
    case 25:
    case 26:
        if (isDizzy() || (field_0x3ac & 0x100)) {
            switch (field_0x564) {
            default:
            setRno(this, 1, 3, 0, 0);
            return 1;
            case OBJ_ID_EM60:
            case OBJ_ID_EM64:
            case OBJ_ID_EM65:
                setRno(this, 1, 1, 0, 0);
                break;
            }
        } else {
            switch (field_0x564) {
            default:
                if (CoreSave.getGameLevel() == 5) {
                    setRno(this, 1, 1, 0, 0);
                } else {
                    switch (field_0x564) {
                    default:
                        switch (m_pDamageTake->getNo46()) {
                        case 25:
                            setRno(this, 1, 1, 0, 0);
                            break;
                        case 26:
                            if (field_0x17c1 == 0 && CoreSave.getGameLevel() < 5) {
                                setRno(this, 1, 3, 0, 0);
                            } else {
                                setRno(this, 1, 1, 0, 0);
                            }
                            break;
                        default:
                            if (field_0x17c1 == 0 && CoreSave.getGameLevel() < 5) {
                                setRno(this, 1, 3, 0, 0);
                            } else {
                                setRno(this, 1, 1, 0, 0);
                            }
                            break;
                        }
                        break;
                    case OBJ_ID_EM0A:
                    case OBJ_ID_EM0B:
                    case OBJ_ID_EM0C:
                    case OBJ_ID_EM0D:
                    case OBJ_ID_EM0E:
                    case OBJ_ID_EM18:
                    case OBJ_ID_EM20:
                    case OBJ_ID_EM21:
                    case OBJ_ID_EM22:
                    case OBJ_ID_EM23:
                    case OBJ_ID_EM45:
                    case OBJ_ID_EM46:
                    case OBJ_ID_EM47:
                    case OBJ_ID_EM4F:
                    case OBJ_ID_EM50:
                    case OBJ_ID_EM51:
                    case OBJ_ID_EM60:
                    case OBJ_ID_EM64:
                    case OBJ_ID_EM65:
                    case OBJ_ID_EM78:
                    case OBJ_ID_EM79:
                        setRno(this, 1, 1, 0, 0);
                        break;
                    }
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
            setRno(this, 1, 3, 0, 0);
            return 1;
            case OBJ_ID_EM60:
            case OBJ_ID_EM64:
            case OBJ_ID_EM65:
                switch (m_pDamageTake->getNo46()) {
                default:
                    setRno(this, 1, 0, 0, 0);
                    break;
                case 1:
                case 14:
                case 16:
                    setRno(this, 1, 1, 0, 0);
                    break;
                }
                break;
            }
        }
        return 1;
    case 12:
    case 15:
        if (isDizzy() || (field_0x3ac & 0x100)) {
            switch (field_0x564) {
            case OBJ_ID_EM60:
            case OBJ_ID_EM64:
            case OBJ_ID_EM65:
                setRno(this, 1, 1, 0, 0);
                break;
            default:
            setRno(this, 1, 4, 0, 0);
            return 1;
            }
        } else {
            switch (field_0x564) {
            case OBJ_ID_EM60:
            case OBJ_ID_EM64:
            case OBJ_ID_EM65:
                setRno(this, 1, 1, 0, 0);
                break;
            default:
            setRno(this, 1, 3, 0, 0);
            return 1;
            }
        }
        return 1;
    case 13:
        if (isDizzy() || (field_0x3ac & 0x100)) {
            switch (field_0x564) {
            case OBJ_ID_EM60:
            case OBJ_ID_EM64:
            case OBJ_ID_EM65:
                setRno(this, 1, 1, 0, 0);
                break;
            default:
            setRno(this, 1, 4, 0, 0);
            return 1;
            }
        } else {
            switch (field_0x564) {
            case OBJ_ID_EM60:
            case OBJ_ID_EM64:
            case OBJ_ID_EM65:
                setRno(this, 1, 1, 0, 0);
                break;
            default:
            setRno(this, 1, 4, 0, 0);
            return 1;
            }
        }
        return 1;
    case 8:
        switch (field_0x564) {
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
        setRno(this, 1, 0, 0, 0);
        return 1;
        default:
            if (isDizzy() || (field_0x3ac & 0x100)) {
                setRno(this, 1, 8, 0, 2);
                return 1;
            }
            if (g_HeatSys.m_HeatMode) {
                setRno(this, 1, 8, 0, 0);
                return 1;
            }
            if (func_0020DA18()) {
                return 1;
            }
            switch (field_0x564) {
            case OBJ_ID_EM0A:
            case OBJ_ID_EM0B:
            case OBJ_ID_EM0C:
            case OBJ_ID_EM0D:
            case OBJ_ID_EM0E:
            case OBJ_ID_EM18:
            case OBJ_ID_EM20:
            case OBJ_ID_EM21:
            case OBJ_ID_EM22:
            case OBJ_ID_EM23:
            case OBJ_ID_EM45:
            case OBJ_ID_EM46:
            case OBJ_ID_EM47:
            case OBJ_ID_EM4F:
            case OBJ_ID_EM50:
            case OBJ_ID_EM51:
            case OBJ_ID_EM64:
            case OBJ_ID_EM65:
            case OBJ_ID_EM78:
            case OBJ_ID_EM79:
            setRno(this, 1, 1, 0, 0);
            return 1;
            default:
            setRno(this, 1, 8, 0, 0);
            return 1;
            }
        }
    case 10:
    case 11:
        switch (field_0x564) {
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
        setRno(this, 1, 0, 0, 0);
        return 1;
        default:
            if (isDizzy() || (field_0x3ac & 0x100)) {
                setRno(this, 1, 8, 0, 3);
                return 1;
            }
            if (func_0020DA18()) {
                return 1;
            }
            setRno(this, 1, 8, 0, 3);
            return 1;
        }
    case 9:
    case 28:
    case 48:
    case 82:
        setRno(this, 1, 8, 0, 2);
        return 1;
    case 85:
        setRno(this, 1, 3, 0, 2);
        return 1;
    case 46:
        setRno(this, 1, 17, 0, 0);
        return 1;
    case 47:
        switch (field_0x564) {
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM18:
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
        case OBJ_ID_EM23:
        case OBJ_ID_EM45:
        case OBJ_ID_EM46:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
        setRno(this, 1, 17, 0, 0);
        return 1;
        default:
        setRno(this, 1, 3, 0, 0);
        return 1;
        }
    case 19:
    case 20:
        switch (field_0x564) {
        default:
            if (isDizzy() || (field_0x3ac & 0x100)) {
                if (m_pDamageTake->getNo46() == 20) {
                    setRno(this, 1, 10, 0, 1);
                } else {
                    setRno(this, 1, 10, 0, 0);
                }
            } else {
                if (CoreSave.getGameLevel() == 5) {
                    setRno(this, 1, 1, 0, 0);
                } else {
                    setRno(this, 1, 10, 0, 0);
                }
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
            setRno(this, 1, 10, 0, 0);
            break;
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
            setRno(this, 1, 0, 0, 0);
            break;
        }
        return 1;
    case 42:
        switch (field_0x564) {
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            setRno(this, 1, 3, 0, 0);
            break;
        default:
            setRno(this, 1, 1, 0, 0);
            break;
        }
        return 1;
    case 49:
        switch (field_0x564) {
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            setRno(this, 1, 3, 0, 0);
            break;
        default:
            setRno(this, 1, 1, 0, 0);
            break;
        }
        return 1;
    case 83:
        setRno(this, 1, 10, 0, 0);
        return 1;
    case 84:
        m_Hp = 0;
        setRno(this, 1, 19, 0, 0);
        return 1;
    case 50:
    case 52:
    case 54:
        switch (field_0x564) {
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            setRno(this, 1, 3, 0, 0);
            break;
        default:
            setRno(this, 1, 1, 0, 0);
            break;
        }
        return 1;
    case 51:
    case 53:
        switch (field_0x564) {
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
            setRno(this, 1, 4, 0, 0);
            break;
        default:
            setRno(this, 1, 3, 0, 0);
            break;
        }
        return 1;
    }
}
