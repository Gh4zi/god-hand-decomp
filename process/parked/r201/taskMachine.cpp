/* r201 0x1248 taskMachine (the battle at the machine), 277 of 276 instructions, 82.7%.
   Stuck: the game keeps the high half of g_Sce in $fp and loads that of g_RoomSave anew at each use ($t0, $t1, $a2);
   here g_RoomSave gets $fp and g_Sce is loaded anew. Everything else that differs follows from it.
   Excluded: the test of ROOM_FLAG_BROKEN with & or bitCk, as break, as else, in the condition of the while; the order of the last two
   steps of the loop; one i for the function; step declared at three places.
   Next idea: fewer uses of g_RoomSave through a small inline function or a local for the free word (FREE_ADD_NUM), then permute.py. */
static void taskMachine() {
    cEmWrap add0(7);
    cEmWrap add1(8);
    cEmWrap add2(9);
    cEmWrap add3(10);
    cEmWrap add4(11);
    int step = MACHINE_START;
    int addTimer = 0;
    int pairTimer = 0;
    cEmWrap *adds[] = {&add0, &add1, &add2, &add3, &add4};
    cEmWrap em0(4);
    cEmWrap em1(5);
    cEmWrap *ems[] = {&em0, &em1};
    g_SceAt.SetDisable(AT_MACHINE);
    if (bitCk(&g_RoomSave.m_pSave->m_Flag, 28)) {
        step = MACHINE_BATTLE;
    }
    if (bitCk(&g_RoomSave.m_pSave->m_Flag, 26)) {
        step = MACHINE_ADD;
    }
    while (Room()->m_Part == PART_MACHINE) {
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BROKEN)) {
            switch (step) {
            case MACHINE_START:
                Sce()->taskExec(taskMachineStart, -1);
                step = MACHINE_SCENE;
                break;
            case MACHINE_SCENE:
                if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_MACHINE) {
                    step = MACHINE_BATTLE;
                }
                break;
            case MACHINE_BATTLE: {
                int num = 0;
                for (u32 i = 0; i < 2; i++) {
                    if (ems[i]->isDead()) {
                        num++;
                    }
                }
                if (num > 0) {
                    step++;
                    addTimer = 2700;
                    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EM_ADD;
                }
                break;
            }
            case MACHINE_ADD:
                if ((u32)g_RoomSave.getFree(FREE_ADD_NUM) < 3) {
                    if (!bitCkTop((u32 *)&g_RoomSave.getFree(FREE_ADD_FLAG), g_RoomSave.getFree(FREE_ADD_NUM))) {
                        if (addTimer++ > ADD_WAIT_TIME) {
                            addTimer = 0;
                            bitOnTop((u32 *)&g_RoomSave.getFree(FREE_ADD_FLAG), g_RoomSave.getFree(FREE_ADD_NUM));
                            g_EmSet.setEm(adds[g_RoomSave.getFree(FREE_ADD_NUM)]->m_No);
                            adds[g_RoomSave.getFree(FREE_ADD_NUM)]->setGoto(*Getplayer()->m_pPos, EM00_GOTO_2, 0, 999999.9f);
                        }
                    } else {
                        if (adds[g_RoomSave.getFree(FREE_ADD_NUM)]->isDead()) {
                            g_RoomSave.getFree(FREE_ADD_NUM)++;
                        }
                    }
                }
                if ((u32)g_RoomSave.getFree(FREE_PAIR_NUM) < 6 && getEmNum() < 2) {
                    if (pairTimer++ > ADD_WAIT_TIME) {
                        pairTimer = 0;
                        Sce()->taskExec(taskAddPair, -1);
                    }
                }
                break;
            }
            if (step >= MACHINE_END) {
                break;
            }
            Sce()->sleep(1);
        } else {
            break;
        }
    }
    g_SceAt.SetDisable(AT_PAIR_POS);
    Sce()->exit();
}
