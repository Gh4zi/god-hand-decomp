/* Move__11cWorldLight
   75%. The stop flags are read from one address: bitCkTop(Sys.m_StopFlag, 17) and (.., 76), like stopCk(); getLightNum() is called once only, its result goes through min(int, int); the rest was not looked at yet */
void cWorldLight::Move() {
    if (bitCk(Sys.m_StopFlag, 14) || bitCk(Sys.m_StopFlag, 83)) {
        return;
    }
    m_FogAreaNo = 0;
    if (m_pFogArea) {
        cVec pos;
        pos = Getplayer()->getWorldTranslation();
        pos.y += 0.5f;
        for (u32 i = 0; i < m_pFogArea->m_Num; i++) {
            if (m_pFogArea->m_Area[i].m_Area.HitCheck(pos) == true) {
                m_FogAreaNo = m_pFogArea->m_Area[i].m_No;
                break;
            }
        }
    }
    if (!(m_Flag & FLAG_CHANGE)) {
        LIGHT_FOG *pFog = getFog();
        if (pFog == 0) {
            m_FogNear = m_FogNear * 0.96f + m_Near1 * 0.04f;
            m_FogFar = m_FogFar * 0.96f + m_Far1 * 0.04f;
            m_FogR = m_FogR * 0.96f + m_R1 * 0.04f;
            m_FogG = m_FogG * 0.96f + m_G1 * 0.04f;
            m_FogB = m_FogB * 0.96f + m_B1 * 0.04f;
        } else {
            m_FogNear = m_FogNear * 0.96f + pFog->m_Near * 0.04f;
            m_FogFar = m_FogFar * 0.96f + pFog->m_Far * 0.04f;
            m_FogR = m_FogR * 0.96f + pFog->m_R * 0.04f;
            m_FogG = m_FogG * 0.96f + pFog->m_G * 0.04f;
            m_FogB = m_FogB * 0.96f + pFog->m_B * 0.04f;
        }
    }
    field_0x16134[0] = 0;
    field_0x16134[1] = 0xFF;
    field_0x16134[2] = 0xFF;
    field_0x16134[3] = 0xFF;
    cVec pos;
    for (cObjBase **p = objbaseArray.begin(); p != objbaseArray.end();) {
        cObjBase **pNow = p++;
        if (!isLightObj((*pNow)->m_Id)) {
            continue;
        }
        if ((*pNow)->m_ModelFlag & (0x80000000 | 0x8000)) {
            continue;
        }
        (*pNow)->m_ModelFlag |= 0x200000;
        if ((*pNow)->m_ModelFlag & 0x80000) {
            continue;
        }
        if (!g_SceAt.isDisp((*pNow)->field_0x2fd)) {
            continue;
        }
        pos = (*pNow)->getWorldTranslation();
        pos.y += 0.5f;
        (*pNow)->m_LightAreaNo = 0;
        if (m_pObjArea == 0) {
            (*pNow)->m_LightAreaNo = 0;
            continue;
        }
        if (isIdInRange((*pNow)->m_Id, OBJ_ID_EF, OBJ_ID_EL)) {
            continue;
        }
        if ((*pNow)->field_0x4a8 & 0x10000000) {
            continue;
        }
        for (int i = m_pObjArea->m_Num - 1; i >= 0; i--) {
            if (m_pObjArea->m_Area[i].m_Area.HitCheck(pos)) {
                (*pNow)->m_LightAreaNo = m_pObjArea->m_Area[i].m_No;
            }
        }
    }
    Set_bg_mode(BG_MODE_COLOR, m_BgR, m_BgG, m_BgB);
    cWorldLight *pWork = &World_light_work;
    for (int i = 0; i < LIGHT_NUM; i++) {
        if (pWork->m_LightTbl[i].m_Time) {
            pWork->m_LightTbl[i].m_Time--;
            if (pWork->m_LightTbl[i].m_Time == 0) {
                pWork->m_LightTbl[i] = pWork->m_LightTbl[pWork->m_LightNum - 1];
                pWork->m_LightTbl[pWork->m_LightNum - 1].m_Type = LIGHT_DATA_TBL::TYPE_NONE;
                pWork->m_LightNum--;
            }
        }
    }
    field_0x16144[0] = field_0x16134[1];
    field_0x16144[1] = field_0x16134[2];
    field_0x16144[2] = field_0x16134[3];
    if (m_Flag & FLAG_CHANGE) {
        if (m_ChangeTime) {
            m_ChangeRate = (f32)m_ChangeCount / m_ChangeTime;
            m_ChangeCount++;
        }
        changeColor(m_NextNo, m_ChangeRate);
        if (m_ChangeRate >= 1.0f) {
            m_ChangeRate = 1.0f;
            Light_curent_set(m_NextNo);
            cFilter_tag.setRoomFilter(m_NextNo);
            m_Flag &= ~FLAG_CHANGE;
        }
    }
    int num = getLightNum() < ANIM_NUM ? getLightNum() : ANIM_NUM;
    for (int i = 0; i < num; i++) {
        LIGHT_DATA_TBL *pLight = getLight(i);
        LIGHT_ANIM *pAnim = getAnim(i);
        if (pLight->m_Flag & LIGHT_DATA_TBL::FLAG_ANIM) {
            switch (pLight->m_AnimType) {
            case LIGHT_DATA_TBL::ANIM_FLICKER:
                pAnim->m_Ang += (pAnim->m_AngTo - pAnim->m_Ang) * 0.05f;
                pAnim->field_0x0c += (pAnim->field_0x08 - pAnim->field_0x0c) * 0.05f;
                pAnim->m_Time--;
                if (pAnim->m_Time == 0) {
                    pAnim->m_AngTo = F16toF32(pLight->field_0x5c) + fRand1_1() * F16toF32(pLight->field_0x62);
                    pAnim->field_0x08 = (pLight->field_0x5e + fRand1_1() * pLight->field_0x61) / 100.0f;
                    pAnim->m_Time = 20;
                }
                break;
            case LIGHT_DATA_TBL::ANIM_STEADY:
            default:
                pAnim->m_Ang = F16toF32(pLight->field_0x5c);
                pAnim->field_0x0c = pLight->field_0x5e / 100.0f;
                break;
            }
            pAnim->m_Turn += (int)((DEG_TO_RAD(pAnim->m_Ang) - PI + PI) / (2.0f * PI) * 256.0f);
        }
    }
}
