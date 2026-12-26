/* 25 instructions short, m_pListWork and its copy at sp+0x10, the entries by four running offsets
   next: a helper of its own for the price and for the new mark; `isNextSame` is right */
void cSubScrShopMain::moveItem() {
    if (m_Cursor2 == LIST_STEP_LIST) {
        m_pWork[WORK_HELP]->m_MessageNo = MESS_NONE;
        m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_NONE;
    }
    m_pWork[WORK_PICTURE_BACK]->show();
    s16 no = -1;
    s16 count = 0;
    int select = 0;
    for (u16 i = 0; i < LINE_NUM; i++) {
        no++;
        int isNext = 0;
        m_pListWork[LIST_NO + i]->m_Number = m_Top + i + 1;
        m_pListWork[LIST_NAME + i]->m_MessageNo = MESS_NO_NAME;
        m_pListWork[LIST_PRICE + i]->m_Number = 0;
        m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
        m_pListWork[LIST_HAVE + i]->show();
        if (no >= SHOP_ITEM_NUM) {
            m_pListWork[LIST_NO + i]->m_Number = 0;
            continue;
        }
        if (ShopItemTbl[no].m_No == SHOP_ITEM::NO_NONE || (!CoreSave.getClearNum() && ShopItemTbl[no].m_Stage >= CoreSave.getNextStage())
            || ShopItemTbl[no].m_Difficulty < CoreSave.getGameDifficulty()) {
            i--;
            continue;
        }
        if (isNeed(ShopItemTbl[no].m_NeedNo)) {
            if (CoreSave.getShopItem(ShopItemTbl[no].m_NeedNo) != 1) {
                i--;
                continue;
            }
            isNext = ShopItemTbl[ShopItemTbl[no].m_NeedNo].m_NameNo == ShopItemTbl[no].m_NameNo ? 1 : 0;
        }
        if (no - 1 < SHOP_ITEM_NUM && isNextSame(no)) {
            i--;
            continue;
        }
        if (isNext == 1) {
            if (i) {
                i--;
            }
            count--;
        }
        count++;
        if (m_Top >= count) {
            i--;
            continue;
        }
        m_LineNo[i] = no;
        m_pListWork[LIST_NAME + i]->m_MessageNo = ShopItemTbl[no].m_NameNo;
        m_pListWork[LIST_PRICE + i]->m_Number = ShopItemTbl[no].m_Price;
        if (i == m_Line) {
            select = no;
        }
        if (CoreSave.getShopItem(ShopItemTbl[no].m_No) != 1 && CoreSave.getGold() >= m_pListWork[LIST_PRICE + i]->m_Number) {
            s8 stage = ShopItemTbl[no].m_Stage;
            m_pListWork[LIST_HAVE + i]->hide();
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE;
            if (!CoreSave.ckClearStage(stage + 1) && stage != -1 && !CoreSave.getClearNum()
                && ShopItemTbl[no].m_NeedNo == SHOP_ITEM::NEED_NONE) {
                m_pListWork[LIST_NEW + i]->show();
            }
        } else if (CoreSave.getShopItem(ShopItemTbl[no].m_No) == 1) {
            m_pListWork[LIST_HAVE + i]->show();
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
        } else {
            s8 stage = ShopItemTbl[no].m_Stage;
            m_pListWork[LIST_HAVE + i]->hide();
            m_pListWork[LIST_NAME + i]->m_TexNo = TEX_LINE_DARK;
            if (!CoreSave.ckClearStage(stage + 1) && stage != -1 && !CoreSave.getClearNum()
                && ShopItemTbl[no].m_NeedNo == SHOP_ITEM::NEED_NONE) {
                m_pListWork[LIST_NEW + i]->show();
            }
        }
        if (m_Cursor2 == LIST_STEP_LIST) {
            m_pWork[WORK_HELP]->m_MessageNo = ShopItemTbl[select].m_HelpNo;
            m_pWork[WORK_HELP + 1]->m_MessageNo = ShopItemTbl[select].m_HelpNo;
        }
    }
    m_pWork[WORK_PICTURE]->show();
    m_pWork[WORK_PICTURE_REEL]->hide();
    switch (ShopItemTbl[select].m_No) {
    case 0:
    case 1:
    case 2:
    case 3:
        m_pWork[WORK_PICTURE]->m_TexNo = 4;
        break;
    case 4:
    case 5:
    case 6:
        m_pWork[WORK_PICTURE]->m_TexNo = 5;
        break;
    case 7:
        m_pWork[WORK_PICTURE]->m_TexNo = 6;
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        m_pWork[WORK_PICTURE]->m_TexNo = 7;
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        m_pWork[WORK_PICTURE_REEL]->m_TexNo = 11;
        m_pWork[WORK_PICTURE]->hide();
        m_pWork[WORK_PICTURE_REEL]->show();
        break;
    case 16:
        m_pWork[WORK_PICTURE]->m_TexNo = 12;
        break;
    case 17:
        m_pWork[WORK_PICTURE]->m_TexNo = 13;
        break;
    }
    int num = m_ItemNum < LINE_NUM ? LINE_NUM : m_ItemNum;
    m_pListWork[LIST_SLIDER]->m_ScaleY = (f32)LINE_NUM / num;
    m_pListWork[LIST_SLIDER]->m_Y = m_pListWork[LIST_SLIDER]->m_pParam->m_Y
        + m_pListWork[LIST_SLIDER]->m_pParam->m_H * (1.0f - m_pListWork[LIST_SLIDER]->m_ScaleY) * (m_Top / ((f32)num - LINE_NUM));
}
