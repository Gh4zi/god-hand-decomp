/* main:0x125048. 94.6%, 955 of 955 instructions. Two things are left:
   1. In the three loops that fill the lists the game loads the number into $a1 and copies it to $s1 (list 3: $s0) at once; all tests before the first
      call use $a1, all behind it the copy. Here one register holds it. Excluded: two variables (int, eCommandNo), a second read of the table, a
      const table, the test or the store in an inline function, a const reference. The value in $a1 must live as long as the copy in the first cse.
   2. In the three loops that mix them the old number is in $a1 and the test of the loop in $a0, here the other way round; perhaps the same cause.
      Excluded: swap by an inline function, unsigned.
   Proven by the rest: the language and the flags are read through an address (langR, bitCk, flagTest), "== 11" and "== HARD" by an inline function that returns
   bool, each count is set in front of its own loop, all eight cases of the costumes and all 31 of the second switch are written out.
   Next: tools/permute.py on one of the loops; a table or a list whose number is a small class.
   For pl00.cpp: #include "CasinoWork.h"; behind HeatSpeed (the tables stand at 0x3BD4A8, 0x3BD4F8, 0x3BD518):
     blows of the god reel by what they cost, 1 to 3 god items
     static int ReelCost1[] = {1, 26, 2, 27, 3, 7, 18, 19, 20, 21, 22, 14, 29, 13, 16, 11, 0, 25, 4};
     static int ReelCost2[] = {12, 5, 23, 28, 10, 8, 17, 30};
     static int ReelCost3[] = {6, 9};
     #define SYS_DATA(no) (Sys.m_pSysData[no] + (u32)Sys.m_pSysData) */
inline bool isCommand(const int &no, int command) { return no == command; }
inline int &langR() { return Sys.m_Language; }

cActionButtonUnit *pl00::moveGodReel() {
    COMMAND_LIST list[32];
    COMMAND_LIST list1[32];
    COMMAND_LIST list2[32];
    COMMAND_LIST list3[32];
    u32 num1 = 0;
    u32 num;
    u32 i;
    u32 j;

    for (i = 0; i < sizeof(ReelCost1) / sizeof(ReelCost1[0]); i++) {
        int no = ReelCost1[i];
        if (langR() != 0 && no == 11) {
            continue;
        }
        if (isCommand(no, 11) || CoreSave.isReelCommand((eCommandNo)no) || bitCk(Sys.m_Flag58c, 19) ||
            flagTest(Sys.m_Flag58c, cSys::FLAG58C_ALL_GOD_REEL)) {
            list1[num1].m_Skill = no;
            num1++;
        }
    }
    if (!CoreSave.isHard() && CoreSave.getGameLevel() >= 2 &&
        (Sys.m_Stage != 0 || (CoreSave.m_pSave->m_Flag & CORE_SAVE::FLAG_COLISEUM && bitTest(g_CasinoWork.m_Flag, 2)))) {
        list1[num1].m_Skill = 15;
        num1++;
    }
    u32 num2 = 0;
    for (i = 0; i < sizeof(ReelCost2) / sizeof(ReelCost2[0]); i++) {
        int no = ReelCost2[i];
        if (langR() != 0 && no == 11) {
            continue;
        }
        if (isCommand(no, 11) || CoreSave.isReelCommand((eCommandNo)no) || bitCk(Sys.m_Flag58c, 19) ||
            flagTest(Sys.m_Flag58c, cSys::FLAG58C_ALL_GOD_REEL)) {
            list2[num2].m_Skill = no;
            num2++;
        }
    }
    u32 num3 = 0;
    for (i = 0; i < sizeof(ReelCost3) / sizeof(ReelCost3[0]); i++) {
        int no = ReelCost3[i];
        if (langR() != 0 && no == 11) {
            continue;
        }
        switch (CoreSave.getCostumeNo()) {
        case 1:
        case 3:
        case 5:
        case 7:
            if (no == 6) {
                continue;
            }
            break;
        case 0:
        case 2:
        case 4:
        case 6:
        default:
            break;
        }
        if (isCommand(no, 11) || CoreSave.isReelCommand((eCommandNo)no) || bitCk(Sys.m_Flag58c, 19) ||
            flagTest(Sys.m_Flag58c, cSys::FLAG58C_ALL_GOD_REEL)) {
            list3[num3].m_Skill = no;
            num3++;
        }
    }
    if (Sys.m_Language == cSys::LANGUAGE_JP && CoreSave.getGameLevel() >= 3) {
        list3[num3].m_Skill = 11;
        num3++;
    }
    switch (CoreSave.getCostumeNo()) {
    case 1:
    case 3:
    case 5:
    case 7:
        list3[num3].m_Skill = 24;
        num3++;
        break;
    case 0:
    case 2:
    case 4:
    case 6:
    default:
        break;
    }
    if (!(bitCk(Sys.m_Flag58c, 19))) {
        for (i = 0; i < 10; i++) {
            for (j = 0; j < num1; j++) {
                u32 no = irand() % num1;
                int old = list1[j].m_Skill;
                list1[j].m_Skill = list1[no].m_Skill;
                list1[no].m_Skill = old;
            }
        }
        for (i = 0; i < 10; i++) {
            for (j = 0; j < num2; j++) {
                u32 no = irand() % num2;
                int old = list2[j].m_Skill;
                list2[j].m_Skill = list2[no].m_Skill;
                list2[no].m_Skill = old;
            }
        }
        for (i = 0; i < 10; i++) {
            for (j = 0; j < num3; j++) {
                u32 no = irand() % num3;
                int old = list3[j].m_Skill;
                list3[j].m_Skill = list3[no].m_Skill;
                list3[no].m_Skill = old;
            }
        }
    }
    num = 0;
    for (i = 0; i < num1; i++) {
        list[num].m_Skill = list1[i].m_Skill;
        num++;
    }
    for (i = 0; i < num2; i++) {
        list[num].m_Skill = list2[i].m_Skill;
        num++;
    }
    for (i = 0; i < num3; i++) {
        list[num].m_Skill = list3[i].m_Skill;
        num++;
    }
    for (i = 0; i < num; i++) {
        switch (list[i].m_Skill) {
        default:
        case 0:
            list[i].m_pTex = (u32 *)SYS_DATA(1);
            break;
        case 1:
            list[i].m_pTex = (u32 *)SYS_DATA(3);
            break;
        case 2:
            list[i].m_pTex = (u32 *)SYS_DATA(4);
            break;
        case 3:
            list[i].m_pTex = (u32 *)SYS_DATA(5);
            break;
        case 4:
            list[i].m_pTex = (u32 *)SYS_DATA(6);
            break;
        case 5:
            list[i].m_pTex = (u32 *)SYS_DATA(7);
            break;
        case 6:
            list[i].m_pTex = (u32 *)SYS_DATA(8);
            break;
        case 7:
            list[i].m_pTex = (u32 *)SYS_DATA(9);
            break;
        case 8:
            list[i].m_pTex = (u32 *)SYS_DATA(10);
            break;
        case 9:
            list[i].m_pTex = (u32 *)SYS_DATA(11);
            break;
        case 10:
            list[i].m_pTex = (u32 *)SYS_DATA(12);
            break;
        case 11:
            list[i].m_pTex = (u32 *)SYS_DATA(13);
            break;
        case 12:
            list[i].m_pTex = (u32 *)SYS_DATA(14);
            break;
        case 13:
            list[i].m_pTex = (u32 *)SYS_DATA(15);
            break;
        case 14:
            list[i].m_pTex = (u32 *)SYS_DATA(16);
            break;
        case 15:
            list[i].m_pTex = (u32 *)SYS_DATA(18);
            break;
        case 16:
            list[i].m_pTex = (u32 *)SYS_DATA(17);
            break;
        case 17:
            list[i].m_pTex = (u32 *)SYS_DATA(19);
            break;
        case 18:
            list[i].m_pTex = (u32 *)SYS_DATA(21);
            break;
        case 19:
            list[i].m_pTex = (u32 *)SYS_DATA(22);
            break;
        case 20:
            list[i].m_pTex = (u32 *)SYS_DATA(23);
            break;
        case 21:
            list[i].m_pTex = (u32 *)SYS_DATA(24);
            break;
        case 22:
            list[i].m_pTex = (u32 *)SYS_DATA(25);
            break;
        case 23:
            list[i].m_pTex = (u32 *)SYS_DATA(26);
            break;
        case 24:
            list[i].m_pTex = (u32 *)SYS_DATA(27);
            break;
        case 25:
            list[i].m_pTex = (u32 *)SYS_DATA(31);
            break;
        case 26:
            list[i].m_pTex = (u32 *)SYS_DATA(28);
            break;
        case 27:
            list[i].m_pTex = (u32 *)SYS_DATA(20);
            break;
        case 28:
            list[i].m_pTex = (u32 *)SYS_DATA(29);
            break;
        case 29:
            list[i].m_pTex = (u32 *)SYS_DATA(30);
            break;
        case 30:
            list[i].m_pTex = (u32 *)SYS_DATA(2);
            break;
        }
        list[i].m_Used = 0;
        f32 dist;
        if (m_pTarget) {
            dist = capVu0MagnitudeSqXZ(*m_pPos, *m_pTarget->getLockOnPos());
        } else {
            dist = 999.9f * 999.9f;
        }
        switch (list[i].m_Skill) {
        default:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 10:
        case 12:
        case 15:
        case 16:
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 26:
        case 27:
        case 28:
        {
            f32 range = 25.0f;
            if (m_pTarget) {
                switch (m_pTarget->field_0x564) {
                default:
                    range = 25.0f;
                    break;
                case OBJ_ID_EM60:
                case OBJ_ID_EM64:
                    range = 49.0f;
                    break;
                case OBJ_ID_EM65:
                    range = 49.0f;
                    break;
                case OBJ_ID_EM6A:
                    range = 100.0f;
                    break;
                }
                if (m_pTarget->m_Hp <= 0) {
                    list[i].m_Used = 1;
                }
            }
            if (dist > range) {
                list[i].m_Used = 1;
            }
            break;
        }
        case 25:
            if (!m_pTarget || m_pTarget->m_Hp <= 0) {
                list[i].m_Used = 1;
            }
            break;
        case 0:
        case 6:
        case 8:
        case 9:
        case 11:
        case 13:
        case 14:
        case 23:
        case 24:
        case 29:
        case 30:
            break;
        }
        switch (list[i].m_Skill) {
        case 5:
        case 8:
        case 10:
        case 12:
        case 17:
        case 23:
        case 28:
        case 30:
            if (CoreSave.getGodItemNum() < 2u) {
                list[i].m_Used = 1;
            }
            break;
        case 6:
        case 9:
        case 24:
            if (CoreSave.getGodItemNum() < 3u) {
                list[i].m_Used = 1;
            }
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 7:
        case 11:
        case 13:
        case 14:
        case 15:
        case 16:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
        case 25:
        case 26:
        case 27:
        case 29:
            break;
        }
        if (m_pTarget && list[i].m_Skill == 25) {
            cVec from;
            cVec to;
            from = *m_pPos;
            to = *m_pTarget->getLockOnPos();
            from.y += 1.0f;
            to.y += 1.0f;
            if (ChkLine(from, to, 0, 0, 7, 0x24, 0, 0, 0, 0, 0, 0, true)) {
                list[i].m_Used = 1;
            }
            if (ChkLine(to, from, 0, 0, 7, 0x24, 0, 0, 0, 0, 0, 0, true)) {
                list[i].m_Used = 1;
            }
        }
        switch (list[i].m_Skill) {
        case 8:
        case 9:
            if (m_Hp >= m_HpMax) {
                list[i].m_Used = 1;
            }
            break;
        case 0:
        case 30:
            if (g_HeatSys.m_HeatGage >= g_HeatSys.m_HeatGageMax) {
                list[i].m_Used = 1;
            }
            break;
        }
        if (m_pTarget) {
            switch (m_pTarget->field_0x564) {
            case OBJ_ID_EM60:
            case OBJ_ID_EM64:
            case OBJ_ID_EM65:
                switch (list[i].m_Skill) {
                case 2:
                case 7:
                case 27:
                    list[i].m_Used = 1;
                    break;
                }
                break;
            case OBJ_ID_EM6A:
                switch (list[i].m_Skill) {
                case 2:
                case 7:
                case 25:
                case 27:
                    list[i].m_Used = 1;
                    break;
                }
                break;
            }
            if (!isIdInRange(m_pTarget->m_Id, OBJ_ID_EM, 0x300)) {
                switch (list[i].m_Skill) {
                case 2:
                case 4:
                case 7:
                case 25:
                case 27:
                    list[i].m_Used = 1;
                    break;
                }
            }
        }
    }
    return g_ActBtn.setCommandList((eScePriority)13, m_Mtx, list, num);
}
