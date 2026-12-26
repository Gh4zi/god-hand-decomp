/* cCockMiddleBoss::move(), 1053 instructions, 1049 in the game, 49% (one round only, all of the content is there, the switch has the game's cases).
   Proven: the two tests of m_BarFlag go through an inline function with a reference (plain tests load once: 1128 instructions). A setter for the four values of m_BarTex gives 904: excluded.
   Stuck: the counter i lies on the stack, needs $fp; i << 2 gets $fp, needs $s7. The game keeps &m_BarTex[0].u0, v0, u1, v1 (this + 0x30C, 0x308, 0x314, 0x310), i << 4 and i << 2 in registers
   and &m_pEm, &m_Rate on the stack. In each case: u0 is stored first, v0, then the jump; u1 and v1 are stored behind the switch (tail joined).
   Next idea: the tail of each case (tools/try.py --diff), then the registers. */
static inline int flagCk(const int &flag, int bit) { return flag & bit; }

void cCockMiddleBoss::move() {
    if (flagTest(Sys.m_Flag584, 3)) {
        return;
    }
    if (flagTest(Sys.m_Flag58c[0], 31)) {
        return;
    }
    removeDead();
    if (!m_pIDData) {
        return;
    }
    f32 step = 36.0f / m_EmNum;
    if (step > 14.0f) {
        step = 14.0f;
    }
    for (u16 i = 0; i < m_EmNum; i++) {
        if (!m_pEm[i] || m_pEm[i]->m_HpMax == 0 || flagCk(m_BarFlag[i], BAR_FLAG_END)) {
            continue;
        }
        if (!flagCk(m_BarFlag[i], BAR_FLAG_START)) {
            switch (m_pEm[i]->field_0x564) {
            case OBJ_ID_EM0B:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 4);
                m_BarTex[i].u0 = 0.405f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.4305f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM08:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 5);
                m_BarTex[i].u0 = 0.51f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.5445f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM1C:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 6);
                m_BarTex[i].u0 = 0.635f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.6715f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM15:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 3);
                m_BarTex[i].u0 = 0.28f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.3005f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM75:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 13);
                m_BarTex[i].u0 = 0.155f;
                m_BarTex[i].v0 = 0.758f;
                m_BarTex[i].u1 = 0.1715f;
                m_BarTex[i].v1 = 0.8125f;
                break;
            case OBJ_ID_EM76:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 21);
                m_BarTex[i].u0 = 0.155f;
                m_BarTex[i].v0 = 0.758f;
                m_BarTex[i].u1 = 0.1715f;
                m_BarTex[i].v1 = 0.8125f;
                break;
            case OBJ_ID_EM78:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 12);
                m_BarTex[i].u0 = 0.897f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.9335f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM79:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 24);
                m_BarTex[i].u0 = 0.897f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.9335f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM70:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 8);
                m_BarTex[i].u0 = 0.772f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.8085f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM71:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 10);
                m_BarTex[i].u0 = 0.897f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.9335f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM72:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 9);
                m_BarTex[i].u0 = 0.53f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.5485f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM73:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 11);
                m_BarTex[i].u0 = 0.04f;
                m_BarTex[i].v0 = 0.758f;
                m_BarTex[i].u1 = 0.0585f;
                m_BarTex[i].v1 = 0.8125f;
                break;
            case OBJ_ID_EM74:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 7);
                m_BarTex[i].u0 = 0.655f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.6735f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM17:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 17);
                m_BarTex[i].u0 = 0.772f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.8085f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM13:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 16);
                m_BarTex[i].u0 = 0.635f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.6715f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM0E:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 15);
                m_BarTex[i].u0 = 0.897f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.9335f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM09:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 18);
                m_BarTex[i].u0 = 0.51f;
                m_BarTex[i].v0 = 0.758f;
                m_BarTex[i].u1 = 0.5445f;
                m_BarTex[i].v1 = 0.8125f;
                break;
            case OBJ_ID_EM1F:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 19);
                m_BarTex[i].u0 = 0.28f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.3005f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM11:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 20);
                m_BarTex[i].u0 = 0.405f;
                m_BarTex[i].v0 = 0.758f;
                m_BarTex[i].u1 = 0.4305f;
                m_BarTex[i].v1 = 0.8125f;
                break;
            case OBJ_ID_EM44:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 23);
                m_BarTex[i].u0 = 0.155f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.1715f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            case OBJ_ID_EM4F:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 25);
                m_BarTex[i].u0 = 0.655f;
                m_BarTex[i].v0 = 0.758f;
                m_BarTex[i].u1 = 0.6735f;
                m_BarTex[i].v1 = 0.8125f;
                break;
            default:
                if (m_pEm[i]->m_Id == OBJ_ID_OM59) {
                    m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 22);
                    m_BarTex[i].u0 = 0.28f;
                    m_BarTex[i].v0 = 0.758f;
                    m_BarTex[i].u1 = 0.3005f;
                    m_BarTex[i].v1 = 0.8125f;
                    break;
                }
            case OBJ_ID_EM14:
                m_pFaceTex[i] = IDSys->pManager->getTexAddr(ID_DATA_MIDDLE_BOSS, 2);
                m_BarTex[i].u0 = 0.155f;
                m_BarTex[i].v0 = 0.625f;
                m_BarTex[i].u1 = 0.1715f;
                m_BarTex[i].v1 = 0.6875f;
                break;
            }
            m_Rate[i] = (f32)m_pEm[i]->m_Hp / (f32)m_pEm[i]->m_HpMax;
            if (i == 0) {
                m_BarID[0].getIDWork(BAR_WORK_ROOT)->m_Color.c.a = 0x80;
            } else {
                m_BarID[i].getIDWork(BAR_WORK_ROOT)->m_Color.c.a = 0x20;
            }
            m_Pos[i].y = m_ID.getIDWork(WORK_ROOT)->m_Y;
            m_BarFlag[i] |= BAR_FLAG_START;
        }
        cIDWork *root = m_BarID[i].getIDWork(BAR_WORK_ROOT);
        cIDWork *bar = m_BarID[i].getIDWork(BAR_WORK_RATE);
        cIDWork *damage = m_BarID[i].getIDWork(BAR_WORK_DAMAGE);
        bar->m_V0 = m_BarTex[i].v0;
        bar->m_U0 = m_BarTex[i].u0;
        bar->m_V1 = m_BarTex[i].v1;
        bar->m_U1 = m_BarTex[i].u1;
        if (flagCk(m_BarFlag[i], BAR_FLAG_END)) {
            if (m_Alpha[i] >= 0.0001f) {
                m_Alpha[i] *= 0.8f;
            } else {
                m_Alpha[i] = 0.0f;
            }
        }
        f32 rate = (f32)m_pEm[i]->m_Hp / (f32)m_pEm[i]->m_HpMax;
        if (m_Rate[i] != rate) {
            m_DamageWait[i] = DAMAGE_WAIT;
            if (m_pDispID[0] != &m_BarID[i]) {
                setFront(i, 0);
            }
        }
        if (m_pDispID[0] == &m_BarID[i]) {
            m_ID.getIDWork(WORK_FACE)->m_pTex = m_pFaceTex[i];
        }
        bar->m_ScaleX = rate;
        damage->m_ScaleX = m_DamageRate[i];
        if (m_DamageWait[i] == 0) {
            m_DamageRate[i] -= (m_DamageRate[i] - rate) * 0.07f;
        } else {
            m_DamageWait[i]--;
        }
        m_Rate[i] = rate;
        m_Pos[i].y += (m_ID.getIDWork(WORK_ROOT)->m_pParam->m_Y + step * i + 14.0f - m_Pos[i].y) * 0.5f;
        root->m_X = i * 6.0f + 75.0f;
        root->m_Y = m_Pos[i].y;
        if (!(m_Flag & FLAG_SHOW)) {
            m_Pos[i].y = -100.0f;
        }
        m_BarID[i].move();
    }
    m_ID.getIDWork(WORK_NAME)->show();
    m_EndX = m_ID.getIDWork(WORK_ROOT)->m_pParam->m_X;
    m_EndY = m_ID.getIDWork(WORK_ROOT)->m_pParam->m_Y;
    if (m_pEm[0]) {
        switch (m_pEm[0]->field_0x564) {
        case OBJ_ID_EM08:
        case OBJ_ID_EM09:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM11:
        case OBJ_ID_EM13:
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
        case OBJ_ID_EM17:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1F:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
        case OBJ_ID_EM78:
            break;
        default:
            if (m_pEm[0]->m_Id == OBJ_ID_OM59) {
                m_ID.getIDWork(WORK_NAME)->hide();
                m_EndX -= 10.0f;
                m_EndY -= 10.0f;
            }
            break;
        }
    }
    if (m_EmNum) {
        m_ID.getIDWork(WORK_ROOT)->m_X += 10.0f;
        if (m_ID.getIDWork(WORK_ROOT)->m_X >= m_EndX) {
            m_ID.getIDWork(WORK_ROOT)->m_X = m_EndX;
        }
        m_ID.getIDWork(WORK_ROOT)->m_Y += 10.0f;
        if (m_ID.getIDWork(WORK_ROOT)->m_Y >= m_EndY) {
            m_ID.getIDWork(WORK_ROOT)->m_Y = m_EndY;
        }
    } else {
        m_ID.getIDWork(WORK_ROOT)->m_X -= 10.0f;
        if (m_ID.getIDWork(WORK_ROOT)->m_X <= -100.0f) {
            m_ID.getIDWork(WORK_ROOT)->m_X = -100.0f;
        }
        m_ID.getIDWork(WORK_ROOT)->m_Y -= 10.0f;
        if (m_ID.getIDWork(WORK_ROOT)->m_Y <= m_EndY) {
            m_ID.getIDWork(WORK_ROOT)->m_Y = m_EndY;
        }
    }
    if (!(m_Flag & FLAG_SHOW)) {
        m_ID.getIDWork(WORK_ROOT)->m_X = -100.0f;
    }
    m_ChangeWait--;
    if (m_ChangeWait < 0) {
        m_ChangeWait = 0;
    }
    m_ID.move();
}
