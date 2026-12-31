/* 89.1% as written (93.8% with ShopItemTbl[i].isNeed() for the test and a helper with two returns for the test of NO_NONE, but then a movn too many).
   Only the third loop (the items) is open: the game reads m_NeedNo with an address of its own, ShopItemTbl + 4 + i * 28, made in the loop, as moveItem does behind a label: so there is
   the end of a block between the test of m_No and this read (an if that the compiler removed?). It keeps 0x22 and 1 in $fp and $s7 over the loop, not ShopItemTbl and 28.
   No change: the test as switch, as empty if with else, do { } while (0) in front; a second test of i behind it: 89.9%.
   The one i for all loops is right (it gets $s4 as soon as the third loop has the game's length); all other registers follow from this loop */
void cSubScrShopMain::move() {
    int i;
    bitOnTop(&Sys.m_StopFlag2, 0);
    bitOnTop(&Sys.m_StopFlag2, 10);
    m_pWork[WORK_HELP]->m_MessageNo = MESS_NONE;
    m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_NONE;
    bitOff(m_pWork[WORK_HELP]->m_Flag, WORK_NO_JP);
    bitOff(m_pWork[WORK_HELP + 1]->m_Flag, WORK_NO_JP);
    bitOff(m_pWork[WORK_KIND]->m_Flag, WORK_NO_JP);
    bitOff(m_pWork[WORK_KIND_SHADOW]->m_Flag, WORK_NO_JP);
    m_pWork[WORK_ANSWER_CURSOR]->hide();
    m_pWork[WORK_ANSWER]->hide();
    m_pWork[WORK_GOLD]->m_Number = CoreSave.getGold();
    switch (getSubScr()->m_ShopNo) {
    case SHOP_BUY:
        m_pWork[WORK_MENU_SELL]->hide();
        break;
    case SHOP_SELL:
        m_pWork[WORK_MENU_SELL]->show();
        break;
    }
    m_pWork[WORK_PICTURE_BACK]->hide();
    m_pWork[WORK_PICTURE]->hide();
    m_pWork[WORK_PICTURE_REEL]->hide();
    m_pWork[WORK_KIND]->m_MessageNo = MESS_NONE;
    m_pWork[WORK_KIND + 1]->m_MessageNo = MESS_NONE;
    m_pWork[WORK_KIND]->hide();
    m_pWork[WORK_KIND + 1]->hide();
    m_pListWork[LIST_PL]->hide();
    for (i = 0; i < LINE_NUM; i++) {
        m_pListWork[LIST_NEW + i]->hide();
    }
    m_CommandNum = 0;
    for (i = 0; i < SHOP_COMMAND_NUM; i++) {
        if (ShopCommandTbl[i].m_Stage != -1 && (ShopCommandTbl[i].m_Stage < CoreSave.getNextStage() || CoreSave.getClearNum())) {
            m_CommandNum++;
        }
    }
    m_ItemNum = 0;
    for (i = 0; i < SHOP_ITEM_NUM; i++) {
        ItemNo = i;
        if (ShopItemTbl[i].m_No == SHOP_ITEM::NO_NONE) {
            continue;
        }
        int need = ShopItemTbl[i].m_NeedNo;
        if (isNeed(need)) {
            if (ShopItemTbl[i].m_Stage < CoreSave.getNextStage() || CoreSave.getClearNum()) {
                if (CoreSave.getShopItem(need) == 1 && ShopItemTbl[i].m_NameNo != ShopItemTbl[need].m_NameNo
                    && ShopItemTbl[i].m_Difficulty >= CoreSave.getGameDifficulty()) {
                    m_ItemNum++;
                }
            }
        } else {
            if (ShopItemTbl[i].m_Stage < CoreSave.getNextStage() || CoreSave.getClearNum()) {
                m_ItemNum++;
            }
        }
    }
    switch (m_Cursor) {
    case STEP_START:
        m_Cursor = STEP_MENU;
        break;
    case STEP_MENU:
        switch (getSubScr()->m_ShopNo) {
        case SHOP_BUY:
            m_pWork[WORK_MENU_CURSOR]->m_X = MenuX[m_Menu];
            m_pWork[WORK_MENU_CURSOR]->m_ScaleX = 1.0f;
            switch (m_Menu) {
            case MENU_SKILL:
                m_pListWork[LIST_TITLE]->show();
                m_pListWork[LIST_TITLE + 1]->hide();
                m_pListWork[LIST_TITLE + 2]->hide();
                m_pWork[WORK_HELP]->m_MessageNo = 0x2005;
                m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2005;
                break;
            case MENU_COMMAND:
                m_pListWork[LIST_TITLE]->hide();
                m_pListWork[LIST_TITLE + 1]->show();
                m_pListWork[LIST_TITLE + 2]->hide();
                m_pWork[WORK_HELP]->m_MessageNo = 0x2006;
                m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2006;
                break;
            case MENU_ITEM:
                m_pListWork[LIST_TITLE]->hide();
                m_pListWork[LIST_TITLE + 1]->hide();
                m_pListWork[LIST_TITLE + 2]->show();
                m_pWork[WORK_HELP]->m_MessageNo = 0x2007;
                m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2007;
                break;
            default:
                m_pWork[WORK_HELP]->m_MessageNo = 0x2008;
                m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2008;
                m_pWork[WORK_MENU_CURSOR]->m_ScaleX = 0.67f;
                break;
            }
            break;
        case SHOP_SELL:
            switch (m_Menu) {
            case 0:
                m_pListWork[LIST_TITLE]->show();
                m_pListWork[LIST_TITLE + 1]->hide();
                m_pListWork[LIST_TITLE + 2]->hide();
                m_pWork[WORK_MENU_CURSOR]->m_X = MenuX[0];
                m_pWork[WORK_MENU_CURSOR]->m_ScaleX = 1.0f;
                m_pWork[WORK_HELP]->m_MessageNo = 0x2009;
                m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2009;
                break;
            case 1:
                m_pWork[WORK_MENU_CURSOR]->m_ScaleX = 0.67f;
                m_pWork[WORK_MENU_CURSOR]->m_X = 148.0f;
                m_pWork[WORK_HELP]->m_MessageNo = 0x2008;
                m_pWork[WORK_HELP + 1]->m_MessageNo = 0x2008;
                break;
            }
            break;
        }
        break;
    case STEP_LIST_IN:
        m_pListWork[LIST_ALL]->m_X += LIST_SPEED;
        if (m_pListWork[LIST_ALL]->m_X > m_pListWork[LIST_ALL]->m_pParam->m_X) {
            m_pListWork[LIST_ALL]->m_X = m_pListWork[LIST_ALL]->m_pParam->m_X;
            switch (m_Menu) {
            case MENU_SKILL:
                m_Cursor = STEP_SKILL;
                break;
            case MENU_COMMAND:
                m_Cursor = STEP_COMMAND;
                break;
            case MENU_ITEM:
                m_Cursor = STEP_ITEM;
                break;
            }
        }
        moveCursor();
        m_Cursor2 = LIST_STEP_START;
        switch (m_Menu) {
        case MENU_SKILL:
            moveSkill();
            break;
        case MENU_COMMAND:
            moveCommand();
            break;
        case MENU_ITEM:
            moveItem();
            break;
        }
        break;
    case STEP_SKILL:
        moveCursor();
        moveSkill();
        break;
    case STEP_COMMAND:
        moveCursor();
        moveCommand();
        break;
    case STEP_ITEM:
        moveCursor();
        moveItem();
        break;
    case STEP_LIST_OUT:
        moveItem();
        moveCommand();
        moveSkill();
        m_pListWork[LIST_ALL]->m_X -= LIST_SPEED;
        if (m_pListWork[LIST_ALL]->m_X < m_pListWork[LIST_ALL]->m_pParam->m_X - LIST_MOVE) {
            m_Cursor2 = LIST_STEP_START;
            m_Cursor = STEP_MENU;
        }
        break;
    case STEP_END:
        m_Cursor = STEP_START;
        m_NextId = SUB_SCR_BACK;
        break;
    }
    m_ListId.move();
    m_IdBase.move();
    m_PowerId.move();
}
