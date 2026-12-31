/* 97.2%, the same length, only two things are left:
   1. six addresses on the stack (sp + 0x08 to 0x1C) in another order: m_ListId and the one in $a0 come first in the game, the other four follow in our order.
      The order comes from the hash table of gcse, so from the number of instructions at that time; it may follow by itself from 2.
   2. in the last loop `button` gets $t1, needs $t0, and `j - 1` of the switch the other way round.
   Decided: the hidden arrow of the first loop is onFlag(cIDWork::HIDE), hide() gives other registers.
   Excluded for 2.: the place and the width of `button`, no first value, the order of the cases, switch (j - 1), one `button` or one `j` for the whole function (80%),
   onFlag / offFlag for hide() / show() at all other places, one flag for isSet and isFound. A reference or an inline function for the four numbers of the picture is worse (94.8%). Measured (tools/lreg.py, also for $t registers): j - 1 has 6 uses / 20 = 600, button 12 / 128 = 281; 128 is the double of 64, because its first value is a constant.
   button needs more than 600: every case with its own `button = n; break;` (joined later) gives 16 / 144 = 444, with the else arm of the picture twice as well 18 / 152 = 474.
   For 1.: the table of gcse has to have a size of 785 to 808 (now 779, 1557 instructions): 11 to 58 instructions more in front of the pass that vanish later. The test of the language as two nested ifs with
   the else arm twice (1581, table 791) puts all six addresses right (98.36%), but five instructions stay. So the two causes are one: code that stood twice near the pictures of the buttons.
   The tables stand in front of init(); names for config/symbols/cSubScrWaza.csv: 0x41ff80 LineY, 0x41ff98 ListX, 0x41ffa0 ButtonUv, 0x420000 CursorPos, all static */
/* a part of a picture */
struct UV_RECT {
    f32 u0;
    f32 v0;
    f32 u1;
    f32 v1;
};

/* the places of the lines, of the list on each page and of the cursor */
static const s16 LineY[9] = {87, 120, 153, 186, 219, 252, 285, 318, 351};
static const f32 ListX[2] = {175.0f, 10.0f};
/* the three buttons for the blows, with both arrangements */
static const UV_RECT ButtonUv[2][3] = {
    {{0.5f, 0.0f, 0.75f, 0.25f}, {0.25f, 0.0f, 0.5f, 0.25f}, {0.75f, 0.0f, 1.0f, 0.25f}},
    {{0.5f, 0.0f, 0.75f, 0.25f}, {0.25f, 0.0f, 0.5f, 0.25f}, {0.75f, 0.0f, 1.0f, 0.25f}},
};
static const cIDPoint CursorPos[2][cSubScrWaza::COMBO_NUM] = {
    {{11.0f, 30.0f}, {11.0f, 70.0f}, {11.0f, 110.0f}, {11.0f, 150.0f}, {11.0f, 190.0f}, {11.0f, 230.0f}},
    {{195.0f, 30.0f}, {195.0f, 70.0f}, {195.0f, 110.0f}, {195.0f, 150.0f}, {195.0f, 190.0f}, {195.0f, 230.0f}},
};

void cSubScrWaza::move() {
    SKILL_DATA *pData;
    u16 i;
    m_pWork[WORK_KIND]->m_MessageNo = MESS_NO_KIND;
    m_pWork[WORK_KIND + 1]->m_MessageNo = MESS_NO_KIND;
    m_pWork[WORK_KIND_BACK]->hide();
    m_pWork[WORK_KIND_BACK + 1]->hide();
    for (i = WORK_COMBO_SHOP; i < WORK_KEY_SHOP + KEY_NUM; i++) {
        m_pWork[i]->hide();
    }
    if (m_IsBack & 1) {
        m_Select = SELECT_BACK;
    }
    if (m_Select != SELECT_BACK) {
        m_pWork[WORK_CURSOR]->m_X = CursorPos[m_Page][m_Select].x;
        m_pWork[WORK_CURSOR]->m_Y = CursorPos[m_Page][m_Select].y;
        m_pWork[WORK_CURSOR]->show();
        m_pWork[WORK_BACK]->hide();
    } else {
        m_pWork[WORK_CURSOR]->hide();
        m_pWork[WORK_BACK]->show();
    }
    if (g_SkillList.getNum() > LINE_NUM) {
        m_pListWork[LIST_SLIDER_SIZE]->m_ScaleY = 8.0f / g_SkillList.getNum();
        m_pListWork[LIST_SLIDER]->m_Y = m_pListWork[LIST_SLIDER]->m_pParam->m_Y
            + m_pListWork[LIST_SLIDER_SIZE]->m_pParam->m_H * (1.0f - m_pListWork[LIST_SLIDER_SIZE]->m_ScaleY) * (m_Top / (g_SkillList.getNum() - 8.0f));
    } else {
        m_pListWork[LIST_SLIDER_SIZE]->m_ScaleY = 1.0f;
        m_pListWork[LIST_SLIDER]->m_Y = m_pListWork[LIST_SLIDER]->m_pParam->m_Y;
    }
    m_pWork[WORK_HELP_CLEAR]->m_MessageNo = MESS_NO_KIND;
    m_pWork[WORK_HELP_CLEAR + 1]->m_MessageNo = MESS_NO_KIND;
    switch (m_Cursor) {
    case STEP_COMBO:
    case STEP_END:
        m_pWork[WORK_HELP]->m_MessageNo = MESS_HELP_SELECT;
        m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_HELP_SELECT;
        m_pWork[WORK_HELP_CANCEL]->m_MessageNo = MESS_HELP_CANCEL;
        m_pWork[WORK_HELP_CANCEL + 1]->m_MessageNo = MESS_HELP_CANCEL;
        if (m_Select >= 4 && m_Page == PAGE_COMBO) {
            m_pWork[WORK_HELP_CLEAR]->m_MessageNo = MESS_HELP_CLEAR;
            m_pWork[WORK_HELP_CLEAR + 1]->m_MessageNo = MESS_HELP_CLEAR;
        }
        break;
    default:
        m_pWork[WORK_HELP]->m_MessageNo = MESS_HELP_SET;
        m_pWork[WORK_HELP + 1]->m_MessageNo = MESS_HELP_SET;
        m_pWork[WORK_HELP_CANCEL]->m_MessageNo = MESS_HELP_CANCEL;
        m_pWork[WORK_HELP_CANCEL + 1]->m_MessageNo = MESS_HELP_CANCEL;
        break;
    }
    for (i = 0; i < COMBO_NUM; i++) {
        if (Sys.m_Language == cSys::LANGUAGE_JP && !(Sys.m_Flag58c[2] & 0x800)) {
            m_pWork[WORK_COMBO_BUTTON + i]->m_U0 = ButtonUv[0][0].u0;
            m_pWork[WORK_COMBO_BUTTON + i]->m_V0 = ButtonUv[0][0].v0;
            m_pWork[WORK_COMBO_BUTTON + i]->m_U1 = ButtonUv[0][0].u1;
            m_pWork[WORK_COMBO_BUTTON + i]->m_V1 = ButtonUv[0][0].v1;
        } else {
            m_pWork[WORK_COMBO_BUTTON + i]->m_U0 = ButtonUv[1][0].u0;
            m_pWork[WORK_COMBO_BUTTON + i]->m_V0 = ButtonUv[1][0].v0;
            m_pWork[WORK_COMBO_BUTTON + i]->m_U1 = ButtonUv[1][0].u1;
            m_pWork[WORK_COMBO_BUTTON + i]->m_V1 = ButtonUv[1][0].v1;
        }
        if (m_Page == PAGE_COMBO && m_Select >= i) {
            m_pWork[WORK_COMBO + i]->m_TexNo = TEX_NAME;
        } else {
            m_pWork[WORK_COMBO + i]->m_TexNo = TEX_NAME_DARK;
        }
        if (i < CoreSave.getComboMax(0)) {
            pData = g_SkillList.GetData(CoreSave.getCombo(0, i));
            if (!pData) {
                continue;
            }
            m_pWork[WORK_COMBO + i]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
        } else {
            m_pWork[WORK_COMBO + i]->m_MessageNo = MESS_NO_NAME;
        }
        if (i != COMBO_NUM - 1) {
            if (i < m_ComboST - 1 && (m_Cursor == STEP_COMBO || m_Page == PAGE_COMBO || m_Cursor == STEP_END)) {
                m_pWork[WORK_COMBO_ARROW + i]->show();
            } else {
                m_pWork[WORK_COMBO_ARROW + i]->onFlag(cIDWork::HIDE);
            }
        }
        if (CoreSave.getSkill((PL_SKILL)CoreSave.getCombo(0, i)) == cSkillListManager::SKILL_SHOP) {
            m_pWork[WORK_COMBO_SHOP + i]->show();
        }
    }
    for (i = 0; i < KEY_NUM; i++) {
        int button = 0;
        switch (i) {
        case 2:
            button = 0;
            break;
        case 0:
        case 3:
            button = 1;
            break;
        case 1:
        case 4:
            button = 2;
            break;
        }
        if (Sys.m_Language == cSys::LANGUAGE_JP && !(Sys.m_Flag58c[2] & 0x800)) {
            m_pWork[WORK_KEY_BUTTON + i]->m_U0 = ButtonUv[0][button].u0;
            m_pWork[WORK_KEY_BUTTON + i]->m_V0 = ButtonUv[0][button].v0;
            m_pWork[WORK_KEY_BUTTON + i]->m_U1 = ButtonUv[0][button].u1;
            m_pWork[WORK_KEY_BUTTON + i]->m_V1 = ButtonUv[0][button].v1;
        } else {
            m_pWork[WORK_KEY_BUTTON + i]->m_U0 = ButtonUv[1][button].u0;
            m_pWork[WORK_KEY_BUTTON + i]->m_V0 = ButtonUv[1][button].v0;
            m_pWork[WORK_KEY_BUTTON + i]->m_U1 = ButtonUv[1][button].u1;
            m_pWork[WORK_KEY_BUTTON + i]->m_V1 = ButtonUv[1][button].v1;
        }
        if (m_Page == PAGE_KEY && m_Select == i) {
            m_pWork[WORK_KEY + i]->m_TexNo = TEX_NAME;
        } else {
            m_pWork[WORK_KEY + i]->m_TexNo = TEX_NAME_DARK;
        }
        pData = g_SkillList.GetData(CoreSave.getCombo(i + 1, 0));
        if (!pData) {
            m_pWork[WORK_KEY + i]->m_MessageNo = MESS_NO_NAME;
        } else {
            m_pWork[WORK_KEY + i]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
            if (CoreSave.getSkill((PL_SKILL)CoreSave.getCombo(i + 1, 0)) == cSkillListManager::SKILL_SHOP) {
                m_pWork[WORK_KEY_SHOP + i]->show();
            }
        }
    }
    if (m_Cursor == STEP_LIST && m_Page == PAGE_COMBO) {
        bitOff(m_pWork[WORK_PAGE_KEY]->m_Flag, cIDWork::NO_3);
        bitOn(m_pWork[WORK_PAGE_COMBO]->m_Flag, cIDWork::NO_3);
    } else if (m_Cursor == STEP_LIST && m_Page == PAGE_KEY) {
        bitOn(m_pWork[WORK_PAGE_KEY]->m_Flag, cIDWork::NO_3);
        bitOff(m_pWork[WORK_PAGE_COMBO]->m_Flag, cIDWork::NO_3);
    } else {
        bitOff(m_pWork[WORK_PAGE_KEY]->m_Flag, cIDWork::NO_3);
        bitOff(m_pWork[WORK_PAGE_COMBO]->m_Flag, cIDWork::NO_3);
    }
    if (m_Select != SELECT_BACK) {
        m_pWork[WORK_SHOP_HELP]->show();
        if (m_Cursor == STEP_COMBO && m_Page == PAGE_COMBO && CoreSave.getSkill((PL_SKILL)CoreSave.getCombo(0, m_Select)) == cSkillListManager::SKILL_SHOP) {
            m_pWork[WORK_SHOP_HELP]->m_X = m_pWork[WORK_COMBO_SHOP + m_Select]->m_DispX - 1.0f;
            m_pWork[WORK_SHOP_HELP]->m_Y = m_pWork[WORK_COMBO_SHOP + m_Select]->m_DispY - 22.0f;
        } else if (m_Cursor == STEP_COMBO && m_Page == PAGE_KEY && CoreSave.getSkill((PL_SKILL)CoreSave.getCombo(m_Select + 1, 0)) == cSkillListManager::SKILL_SHOP) {
            m_pWork[WORK_SHOP_HELP]->m_X = m_pWork[WORK_KEY_SHOP + m_Select]->m_DispX - 1.0f;
            m_pWork[WORK_SHOP_HELP]->m_Y = m_pWork[WORK_KEY_SHOP + m_Select]->m_DispY - 22.0f;
        } else {
            m_pWork[WORK_SHOP_HELP]->hide();
        }
    } else {
        m_pWork[WORK_SHOP_HELP]->hide();
    }
    switch (m_Cursor) {
    case STEP_COMBO:
        if (m_Select == SELECT_BACK) {
            if (m_pPl->m_Rno2 == 2) {
                m_pPl->SubscreenMode(1);
            }
        } else if (m_Page == PAGE_COMBO) {
            if (CoreSave.getComboMax(0) > m_Select && g_SkillList.GetData(CoreSave.getCombo(0, m_Select))
                && ((u8)m_pPl->m_Rno2 < 3 || m_SkillNo != CoreSave.getCombo(0, m_Select))) {
                m_pPl->SubscreenMotSet(CoreSave.getCombo(0, m_Select));
                m_SkillNo = CoreSave.getCombo(0, m_Select);
                memset(m_PowerTime, 0, sizeof(m_PowerTime));
                m_PowerNo = 0;
                m_PlFlagOld = 0;
                m_pPl->field_0x3ac = 0;
            }
        } else {
            if (g_SkillList.GetData(CoreSave.getCombo(m_Select + 1, 0))
                && ((u8)m_pPl->m_Rno2 < 3 || m_SkillNo != CoreSave.getCombo(m_Select + 1, 0))) {
                m_pPl->SubscreenMotSet(CoreSave.getCombo(m_Select + 1, 0));
                m_SkillNo = CoreSave.getCombo(m_Select + 1, 0);
                memset(m_PowerTime, 0, sizeof(m_PowerTime));
                m_PowerNo = 0;
                m_PlFlagOld = 0;
                m_pPl->field_0x3ac = 0;
            }
        }
        break;
    case STEP_LIST:
        pData = g_SkillList.GetSaveData(m_Top + m_Line);
        if (pData && ((u8)m_pPl->m_Rno2 < 3 || m_SkillNo != pData->m_SkillNo)) {
            m_pPl->SubscreenMotSet(pData->m_SkillNo);
            m_SkillNo = pData->m_SkillNo;
            memset(m_PowerTime, 0, sizeof(m_PowerTime));
            m_PowerNo = 0;
            m_PlFlagOld = 0;
            m_pPl->field_0x3ac = 0;
        }
        break;
    case STEP_END:
        if (m_pPl->m_Rno2 == 2) {
            m_pPl->SubscreenMode(1);
        }
        break;
    }
    if (m_pPl->field_0x3ac & 3 & ~m_PlFlagOld) {
        m_PowerTime[m_PowerNo] = POWER_TIME;
        m_Power[m_PowerNo] = pl_skill_power_tbl[m_SkillNo].m_Power[m_PowerNo];
        m_PowerNo++;
        if (pl_skill_power_tbl[m_SkillNo].m_Power[m_PowerNo] == 0) {
            m_PowerNo = 0;
        }
    }
    m_PlFlagOld = m_pPl->field_0x3ac;
    for (i = 0; i < POWER_NUM; i++) {
        m_PowerTime[i]--;
        if (m_PowerTime[i] < 0) {
            m_PowerTime[i] = 0;
            m_Power[i] = 0;
        }
    }
    printf(64, 60, 0, 13, "No  :%d", m_PowerNo);
    for (i = 0; i < POWER_NUM; i++) {
        printf(64, i * 20 + 80, 0, 13, "DAME:%d", m_Power[i]);
    }
    if (m_Page == PAGE_COMBO) {
        m_pListWork[LIST_ALL]->m_X = ListX[PAGE_COMBO];
    } else {
        m_pListWork[LIST_ALL]->m_X = ListX[PAGE_KEY];
    }
    m_pListWork[LIST_CURSOR]->m_Y = LineY[m_Line];
    m_pListWork[LIST_SHOP_HELP]->show();
    pData = g_SkillList.GetSaveData(m_Top + m_Line);
    if (pData && m_Cursor == STEP_LIST) {
        if (CoreSave.getSkill((PL_SKILL)pData->m_SkillNo) == cSkillListManager::SKILL_SHOP) {
            m_pListWork[LIST_SHOP_HELP]->m_Y = m_pListWork[LIST_SHOP + m_Line]->m_Y - 23.0f;
        } else {
            m_pListWork[LIST_SHOP_HELP]->hide();
        }
    } else {
        m_pListWork[LIST_SHOP_HELP]->hide();
    }
    for (i = 0; i < LINE_NUM; i++) {
        m_pListWork[LIST_NAME + i]->m_MessageNo = MESS_NO_NAME;
        m_pListWork[LIST_NAME + i]->m_TexNo = TEX_NAME_DARK;
        m_pListWork[LIST_SHOP + i]->hide();
        m_pListWork[LIST_NEW + i]->hide();
        if (i >= g_SkillList.getNum()) {
            m_pListWork[LIST_NO + i]->m_Number = 0;
        } else {
            pData = g_SkillList.GetSaveData(m_Top + i);
            if (pData) {
                u32 j = 0;
                int isSet = 0;
                m_pListWork[LIST_NO + i]->m_Number = pData->m_SortNo + 1;
                m_pListWork[LIST_NAME + i]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
                for (j = 0; j < CoreSave.getComboMax(0); j++) {
                    if (CoreSave.getCombo(0, j) == pData->m_SkillNo) {
                        isSet = 1;
                        break;
                    }
                }
                if (!isSet) {
                    for (j = 1; j < KEY_NUM + 1; j++) {
                        if (CoreSave.getCombo(j, 0) == pData->m_SkillNo) {
                            isSet = 1;
                            break;
                        }
                    }
                }
                if (isSet == 1) {
                    m_pListWork[LIST_NAME + i]->m_TexNo = TEX_NAME_SET;
                } else {
                    m_pListWork[LIST_NAME + i]->m_TexNo = TEX_NAME;
                }
                if (g_SkillList.ckNewData(m_Top + i)) {
                    m_pListWork[LIST_NEW + i]->show();
                }
                if (CoreSave.getSkill((PL_SKILL)pData->m_SkillNo) == cSkillListManager::SKILL_SHOP) {
                    m_pListWork[LIST_SHOP + i]->show();
                } else {
                    m_pListWork[LIST_SHOP + i]->hide();
                }
            }
        }
    }
    m_pWork[WORK_USED]->hide();
    if (m_Cursor == STEP_LIST) {
        int isFound = 0;
        for (u32 j = 0; j < CoreSave.getComboMax(0); j++) {
            pData = g_SkillList.GetSaveData(m_Top + m_Line);
            if (pData && CoreSave.getCombo(0, j) == pData->m_SkillNo) {
                m_pWork[WORK_USED]->show();
                m_pWork[WORK_USED]->m_MessageNo = MESS_USED;
                m_pWork[WORK_USED + 1]->m_MessageNo = MESS_USED;
                m_pWork[WORK_USED_NAME]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
                m_pWork[WORK_USED_BUTTON]->show();
                bitOn(m_pWork[WORK_USED_KEY]->m_Flag, WORK_NO_HIDE);
                if (Sys.m_Language == cSys::LANGUAGE_JP && !(Sys.m_Flag58c[2] & 0x800)) {
                    m_pWork[WORK_USED_BUTTON]->m_U0 = ButtonUv[0][0].u0;
                    m_pWork[WORK_USED_BUTTON]->m_V0 = ButtonUv[0][0].v0;
                    m_pWork[WORK_USED_BUTTON]->m_U1 = ButtonUv[0][0].u1;
                    m_pWork[WORK_USED_BUTTON]->m_V1 = ButtonUv[0][0].v1;
                } else {
                    m_pWork[WORK_USED_BUTTON]->m_U0 = ButtonUv[1][0].u0;
                    m_pWork[WORK_USED_BUTTON]->m_V0 = ButtonUv[1][0].v0;
                    m_pWork[WORK_USED_BUTTON]->m_U1 = ButtonUv[1][0].u1;
                    m_pWork[WORK_USED_BUTTON]->m_V1 = ButtonUv[1][0].v1;
                }
                isFound = 1;
                break;
            }
        }
        if (!isFound) {
            for (u32 j = 1; j < KEY_NUM + 1; j++) {
                pData = g_SkillList.GetSaveData(m_Top + m_Line);
                if (pData && CoreSave.getCombo(j, 0) == pData->m_SkillNo) {
                    int button = 0;
                    m_pWork[WORK_USED]->show();
                    m_pWork[WORK_USED]->m_MessageNo = MESS_USED;
                    m_pWork[WORK_USED + 1]->m_MessageNo = MESS_USED;
                    m_pWork[WORK_USED_NAME]->m_MessageNo = pData->m_NameNo + MESS_SKILL_NAME;
                    m_pWork[WORK_USED_BUTTON]->show();
                    switch (j) {
                    case 3:
                        button = 0;
                        break;
                    case 1:
                    case 4:
                        button = 1;
                        break;
                    case 2:
                    case 5:
                        button = 2;
                        break;
                    }
                    if (Sys.m_Language == cSys::LANGUAGE_JP && !(Sys.m_Flag58c[2] & 0x800)) {
                        m_pWork[WORK_USED_BUTTON]->m_U0 = ButtonUv[0][button].u0;
                        m_pWork[WORK_USED_BUTTON]->m_V0 = ButtonUv[0][button].v0;
                        m_pWork[WORK_USED_BUTTON]->m_U1 = ButtonUv[0][button].u1;
                        m_pWork[WORK_USED_BUTTON]->m_V1 = ButtonUv[0][button].v1;
                    } else {
                        m_pWork[WORK_USED_BUTTON]->m_U0 = ButtonUv[1][button].u0;
                        m_pWork[WORK_USED_BUTTON]->m_V0 = ButtonUv[1][button].v0;
                        m_pWork[WORK_USED_BUTTON]->m_U1 = ButtonUv[1][button].u1;
                        m_pWork[WORK_USED_BUTTON]->m_V1 = ButtonUv[1][button].v1;
                    }
                    if (j >= 3) {
                        m_pWork[WORK_USED_KEY]->show();
                    } else {
                        m_pWork[WORK_USED_KEY]->hide();
                    }
                    break;
                }
            }
        }
    }
    switch (m_Cursor) {
    case STEP_COMBO:
        if (m_Page == PAGE_COMBO) {
            if (CoreSave.getComboMax(0) > m_Select) {
                setSkillKind(CoreSave.getCombo(0, m_Select));
            }
        } else {
            setSkillKind(CoreSave.getCombo(m_Select + 1, 0));
        }
        break;
    case STEP_LIST:
        pData = g_SkillList.GetSaveData(m_Top + m_Line);
        if (pData) {
            setSkillKind(pData->m_SkillNo);
        }
        break;
    }
    m_IdBase.move();
    m_ListId.move();
    m_PowerId.move();
}
