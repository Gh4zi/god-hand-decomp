/* 21 instructions short: the original keeps m_pListWork at sp+8 and again at sp+0x10
   next: two inline helpers that get m_pListWork */
void cSubScrShopMain::moveCommand() {
    switch (m_Cursor2) {
    case LIST_STEP_START:
        break;
    case LIST_STEP_LIST:
        if (m_CommandNum) {
            m_pWork[WORK_KIND]->show();
        }
        if (Sys.m_Language == cSys::LANGUAGE_JP) {
            bitOn(m_pWork[WORK_HELP]->m_Flag, WORK_NO_JP);
            bitOn(m_pWork[WORK_HELP + 1]->m_Flag, WORK_NO_JP);
            bitOn(m_pWork[WORK_KIND]->m_Flag, WORK_NO_JP);
            bitOn(m_pWork[WORK_KIND_SHADOW]->m_Flag, WORK_NO_JP);
        }
        m_pWork[WORK_HELP]->m_MessageNo = MESS_NONE;
        m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_NONE;
        break;
    case LIST_STEP_ANSWER:
        if (m_CommandNum) {
            m_pWork[WORK_KIND]->show();
        }
        if (Sys.m_Language == cSys::LANGUAGE_JP) {
            bitOn(m_pWork[WORK_KIND]->m_Flag, WORK_NO_JP);
            bitOn(m_pWork[WORK_KIND_SHADOW]->m_Flag, WORK_NO_JP);
        }
        break;
    case LIST_STEP_EQUIP:
        m_pWork[WORK_HELP]->m_MessageNo = 0x200B;
        m_pWork[WORK_HELP + 1]->m_MessageNo = 0x200B;
        m_pWork[WORK_ANSWER]->show();
        m_pWork[WORK_ANSWER_CURSOR]->show();
        m_pWork[WORK_ANSWER_CURSOR]->m_X = AnswerX[m_Answer];
        break;
    case LIST_STEP_END:
        if (m_Bought) {
            m_Cursor2 = LIST_STEP_EQUIP;
        }
        break;
    }
    m_pWork[WORK_PICTURE_BACK]->show();
    if (m_CommandNum) {
        m_pWork[WORK_PICTURE]->show();
    } else {
        m_pWork[WORK_PICTURE]->hide();
    }
    m_pWork[WORK_PICTURE]->m_TexNo = 3;
    m_pWork[WORK_PICTURE_REEL]->hide();
    s16 no = -1;
    s16 count = 0;
    for (s16 i = 0; i < LINE_NUM; i++) {
        no++;
        m_pListWork[LIST_NO + i]->m_Number = i + m_Top + 1;
        m_pListWork[LIST_NAME + i]->m_MessageNo = MESS_NO_NAME;
        m_pListWork[LIST_PRICE + i]->m_Number = 0;
        m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
        m_pListWork[LIST_HAVE + i]->show();
        if (no >= SHOP_COMMAND_NUM) {
            m_pListWork[LIST_NO + i]->m_Number = 0;
            continue;
        }
        if (ShopCommandTbl[no].m_Stage == -1 || (!CoreSave.getClearNum() && ShopCommandTbl[no].m_Stage >= CoreSave.getNextStage())) {
            i--;
            continue;
        }
        count++;
        if (count <= m_Top) {
            i--;
            continue;
        }
        m_LineNo[i] = ShopCommandTbl[no].m_No;
        m_pListWork[LIST_NAME + i]->m_MessageNo = ShopCommandTbl[no].m_NameNo;
        m_pListWork[LIST_PRICE + i]->m_Number = ShopCommandTbl[no].m_Price;
        if (m_Cursor2 == LIST_STEP_LIST && i == m_Line) {
            m_pWork[WORK_HELP]->m_MessageNo = no + MESS_COMMAND_HELP;
            m_pWork[WORK_HELP + 1]->m_MessageNo = no + MESS_COMMAND_HELP;
        }
        if (i == m_Line) {
            if (Sys.m_Language == cSys::LANGUAGE_JP) {
                m_pWork[WORK_KIND]->m_ScaleX = 0.7f;
            } else {
                m_pWork[WORK_KIND]->m_ScaleX = 0.6f;
            }
            m_pWork[WORK_KIND]->m_MessageNo = ShopCommandTbl[no].m_Kind + MESS_COMMAND_KIND;
            m_pWork[WORK_KIND_SHADOW]->m_MessageNo = ShopCommandTbl[no].m_Kind + MESS_COMMAND_KIND;
        }
        if (!CoreSave.ckGodReel((eCommandNo)ShopCommandTbl[no].m_No) && CoreSave.getGold() >= m_pListWork[LIST_PRICE + i]->m_Number) {
            s8 stage = ShopCommandTbl[no].m_Stage;
            m_pListWork[LIST_HAVE + i]->hide();
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE;
            if (!CoreSave.ckClearStage(stage + 1) && stage != -1 && !CoreSave.getClearNum()) {
                m_pListWork[LIST_NEW + i]->show();
            }
        } else if (CoreSave.ckGodReel((eCommandNo)ShopCommandTbl[no].m_No)) {
            m_pListWork[LIST_HAVE + i]->show();
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
        } else {
            s8 stage = ShopCommandTbl[no].m_Stage;
            m_pListWork[LIST_HAVE + i]->hide();
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
            if (!CoreSave.ckClearStage(stage + 1) && stage != -1 && !CoreSave.getClearNum()) {
                m_pListWork[LIST_NEW + i]->show();
            }
        }
    }
    int num = m_CommandNum < LINE_NUM ? LINE_NUM : m_CommandNum;
    m_pListWork[LIST_SLIDER]->m_ScaleY = (f32)LINE_NUM / num;
    m_pListWork[LIST_SLIDER]->m_Y = m_pListWork[LIST_SLIDER]->m_pParam->m_Y
        + m_pListWork[LIST_SLIDER]->m_pParam->m_H * (1.0f - m_pListWork[LIST_SLIDER]->m_ScaleY) * (m_Top / ((f32)num - LINE_NUM));
}
