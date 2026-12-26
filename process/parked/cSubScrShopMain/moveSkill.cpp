/* the branch for the blow of stage 9: `LIST_NEW` is shown at one place with two ways to it; the slider needs SkillListManager in $a0 before the test
   || and else if: both compiled; next: an inline for the slider with the number as u32 */
void cSubScrShopMain::moveSkill() {
    SKILL_DATA *pData;
    m_pPl->m_Rot = cVec(0.0f, 0.0f, 0.0f);
    bitOffTop(&Sys.m_StopFlag2, 8);
    bitOffTop(&Sys.m_StopFlag2, 0);
    bitOffTop(&Sys.m_StopFlag2, 10);
    m_pWork[WORK_PICTURE_BACK]->hide();
    m_pWork[WORK_PICTURE]->hide();
    m_pWork[WORK_PICTURE_REEL]->hide();
    m_pListWork[LIST_PL]->show();
    if (m_pPl->field_0x3ac & 3 & ~m_PlFlagOld) {
        m_PowerTime[m_PowerNo] = POWER_TIME;
        m_Power[m_PowerNo] = pl_skill_power_tbl[m_SkillNo].m_Power[m_PowerNo];
        m_PowerNo++;
        if (pl_skill_power_tbl[m_SkillNo].m_Power[m_PowerNo] == 0) {
            m_PowerNo = 0;
        }
    }
    m_PlFlagOld = m_pPl->field_0x3ac;
    for (u32 j = 0; j < POWER_NUM; j++) {
        m_PowerTime[j]--;
        if (m_PowerTime[j] < 0) {
            m_PowerTime[j] = 0;
            m_Power[j] = 0;
        }
    }
    switch (m_Cursor2) {
    case LIST_STEP_START:
        switch (getSubScr()->m_ShopNo) {
        case SHOP_BUY:
            SkillListManager.RenewList(cSkillListManager::LIST_BUY);
            break;
        case SHOP_SELL:
            SkillListManager.RenewList(cSkillListManager::LIST_SELL);
            break;
        }
        SkillListManager.DataSort_SortNo();
        break;
    case LIST_STEP_LIST:
        pData = SkillListManager.GetSaveData(m_Top + m_Line);
        if (pData) {
            if (SkillListManager.m_Num) {
                m_pWork[WORK_HELP]->m_MessageNo = pData->m_SkillNo + MESS_SKILL_HELP;
                m_pWork[WORK_HELP + 1]->m_MessageNo = pData->m_SkillNo + MESS_SKILL_HELP;
            } else {
                m_pWork[WORK_HELP]->m_MessageNo = MESS_NONE;
                m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_NONE;
            }
        }
        break;
    case LIST_STEP_ANSWER:
        switch (getSubScr()->m_ShopNo) {
        case SHOP_BUY:
            m_pWork[WORK_HELP]->m_MessageNo = MESS_ANSWER;
            m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_ANSWER;
            break;
        case SHOP_SELL:
            m_pWork[WORK_HELP]->m_MessageNo = 0x2002;
            m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2002;
            break;
        }
        break;
    case LIST_STEP_EQUIP:
        m_pWork[WORK_HELP]->m_MessageNo = 0x200A;
        m_pWork[WORK_HELP + 1]->m_MessageNo = 0x200A;
        m_pWork[WORK_ANSWER]->show();
        m_pWork[WORK_ANSWER_CURSOR]->show();
        m_pWork[WORK_ANSWER_CURSOR]->m_X = AnswerX[m_Answer];
        break;
    case LIST_STEP_END:
        if (m_Bought) {
            m_Cursor2 = LIST_STEP_EQUIP;
        } else {
            bitOnTop(&Sys.m_StopFlag2, 8);
            bitOnTop(&Sys.m_StopFlag2, 0);
            bitOnTop(&Sys.m_StopFlag2, 10);
            m_pListWork[LIST_PL]->hide();
            m_pPl->SubscreenMode(1);
        }
        break;
    }
    switch (getSubScr()->m_ShopNo) {
    case SHOP_BUY:
        for (u16 i = 0; i < LINE_NUM; i++) {
            m_pListWork[LIST_NO + i]->m_Number = m_Top + i + 1;
            m_pListWork[LIST_NAME + i]->m_MessageNo = MESS_NO_NAME;
            m_pListWork[LIST_PRICE + i]->m_Number = 0;
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
            m_pListWork[LIST_HAVE + i]->show();
            if (i < SkillListManager.m_Num) {
                pData = SkillListManager.GetSaveData(m_Top + i);
                if (pData) {
                    m_pListWork[LIST_NAME + i]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
                    m_pListWork[LIST_PRICE + i]->m_Number = pData->m_Price;
                    if (SkillListManager.ckData(m_Top + i) == -1 && CoreSave.getGold() >= m_pListWork[LIST_PRICE + i]->m_Number) {
                        m_pListWork[LIST_HAVE + i]->hide();
                        m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE;
                        if ((!CoreSave.ckClearStage(pData->m_Stage + 1) && pData->m_Stage && !CoreSave.getClearNum())
                            || (pData->m_Stage == 9 && CoreSave.getClearNum() == 1 && !CoreSave.ckClearStage(1))) {
                            m_pListWork[LIST_NEW + i]->show();
                        }
                    } else if (SkillListManager.ckData(m_Top + i) != -1) {
                        m_pListWork[LIST_HAVE + i]->show();
                        m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
                    } else {
                        m_pListWork[LIST_HAVE + i]->hide();
                        m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
                        if ((!CoreSave.ckClearStage(pData->m_Stage + 1) && pData->m_Stage && !CoreSave.getClearNum())
                            || (pData->m_Stage == 9 && CoreSave.getClearNum() == 1 && !CoreSave.ckClearStage(1))) {
                            m_pListWork[LIST_NEW + i]->show();
                        }
                    }
                }
            } else {
                m_pListWork[LIST_NO + i]->m_Number = 0;
            }
        }
        break;
    case SHOP_SELL:
        for (u16 i = 0; i < LINE_NUM; i++) {
            m_pListWork[LIST_NO + i]->m_Number = m_Top + i + 1;
            m_pListWork[LIST_HAVE + i]->hide();
            m_pListWork[LIST_NAME + i]->m_MessageNo = MESS_NO_NAME;
            m_pListWork[LIST_PRICE + i]->m_Number = 0;
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
            if (i < SkillListManager.m_Num) {
                pData = SkillListManager.GetSaveData(m_Top + i);
                int isSet = 0;
                if (pData) {
                    u16 j;
                    for (j = 0; j < (u16)CoreSave.getComboST(); j++) {
                        if (pData->m_SkillNo == CoreSave.getCombo(0, j)) {
                            isSet = 1;
                        }
                    }
                    for (j = 0; j < 6; j++) {
                        if (pData->m_SkillNo == CoreSave.getCombo(j + 1, 0)) {
                            isSet = 1;
                        }
                    }
                    m_pListWork[LIST_NAME + i]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
                    m_pListWork[LIST_PRICE + i]->m_Number = pData->m_Price / 2;
                    if (isSet == 1) {
                        m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
                    } else {
                        m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE;
                    }
                }
            } else {
                m_pListWork[LIST_NO + i]->m_Number = 0;
            }
        }
        break;
    }
    u32 num = SkillListManager.m_Num < LINE_NUM ? LINE_NUM : SkillListManager.m_Num;
    m_pListWork[LIST_SLIDER]->m_ScaleY = (f32)LINE_NUM / num;
    m_pListWork[LIST_SLIDER]->m_Y = m_pListWork[LIST_SLIDER]->m_pParam->m_Y
        + m_pListWork[LIST_SLIDER]->m_pParam->m_H * (1.0f - m_pListWork[LIST_SLIDER]->m_ScaleY) * (m_Top / ((f32)num - LINE_NUM));
    if (SkillListManager.GetSaveData(m_Top + m_Line) && m_Cursor2 != LIST_STEP_END
        && ((u8)m_pPl->m_Rno2 < 3 || m_SkillNo != SkillListManager.GetSaveData(m_Top + m_Line)->m_SkillNo) && SkillListManager.m_Num) {
        m_pPl->SubscreenMotSet(SkillListManager.GetSaveData(m_Top + m_Line)->m_SkillNo);
        m_SkillNo = SkillListManager.GetSaveData(m_Top + m_Line)->m_SkillNo;
        memset(m_PowerTime, 0, sizeof(m_PowerTime));
        m_PowerNo = 0;
        m_PlFlagOld = 0;
        m_pPl->field_0x3ac = 0;
    }
    setSkillKind(m_Top + m_Line);
}
