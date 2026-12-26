/* r607 0x610 taskFire (until all three braziers burn), 64%, 318 of 320 instructions, calls and flow right.
   Two loops over ems[6]: the game keeps two pointers (one for m_No, one for the call of the method), the compiler here joins them
   into one; everything behind has other registers for that reason. A pointer `em` beside ems[j] makes two, but the address of ems is
   then made too early (323 instructions). The load of g_RoomSave at the top stands behind the copy of eff[] in the game: the loop begins there.
   Excluded: u32 and int counters, a reference, a local for m_No, while (1) with a break, bitCk and a plain & in the outer test.
   Next idea: a small inline function that gets the array (sets the enemies, starts them), as the sixes stand twice. */
static void taskFire() {
    eEffId eff[] = {eEffId_4, eEffId_5, eEffId_6};
    while (!bitCk(&g_RoomSave.m_pSave->m_Flag, ROOM_BIT_OPEN)) {
        checkEmStart();
        checkAddEm();
        for (int i = 0; i < cR607::FIRE_NUM; i++) {
            cSceAtUnit *unit = g_SceAt.getUnit(i + AT_FIRE);
            if (hasTorch()) {
                unit->ActTypeSet(ACT_TYPE_35, ACT_TYPE_NONE);
            } else {
                unit->ActTypeSet(ACT_TYPE_2, ACT_TYPE_NONE);
            }
            if (ckRoomFlag(i)) {
                if (Room()->m_FireTime[i] == 2700.0f) {
                    Sce()->waitEventStartOk();
                    Sce()->startSoftEvent(SOFT_EVENT_0);
                    cEmWrap ems[] = {6, 7, 8, 10, 11, 12};
                    if (Room()->m_FireNum >= cR607::FIRE_NUM) {
                        if (CoreSave.getGameLevel() >= 3) {
                            ems[2].m_No = 9;
                            g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_HARD;
                        }
                        for (u32 j = 0; j < LAST_EM_NUM; j++) {
                            g_EmSet.setEm(ems[j].m_No);
                            ems[j].setSuspend(false);
                        }
                    }
                    Sce()->setCam("A00");
                    setFlame(i, true, true);
                    Snd.SeCall(SE_BLK_2, 42, -1, -1, 0, 0);
                    if (Room()->m_FireNum >= cR607::FIRE_NUM) {
                        Sce()->sleep(10);
                        setDoor(DOOR_MODE_OPEN);
                        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPEN;
                        for (u32 j = 0; j < LAST_EM_NUM; j++) {
                            cVec goal(0.0f, 0.0f, 5.0f);
                            sceVu0ApplyMatrix(&goal.x, g_EmManage.GetEm(ems[j].m_No)->m_Mtx.m, &goal.x);
                            ems[j].setGoto(goal, EM00_GOTO_2, 0, 999999.9f);
                        }
                    }
                    Sce()->waitCam();
                    Sce()->endSoftEvent();
                    Room()->field_0x28[i] = 0;
                } else if (Room()->m_FireTime[i] < 0.0f) {
                    offRoomFlag(i);
                    Snd.SeFadeOut(Room()->m_FireSe[i], 10);
                    SetEffect(eEffDataType_1, eff[i], 0, 0, -1, (cObj *)-1);
                    KillEffect(eEffDataType_1, (eEffId)(eff[i] - 3), eEspEraseMode_2);
                    setBrazier(i, false);
                    setFlame(i, false, true);
                    Room()->m_FireNum--;
                }
                Room()->m_FireTime[i] -= g_EmManage.GetSpeedRate();
            }
        }
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_FIRE);
    g_SceAt.SetDisable(AT_FIRE + 1);
    g_SceAt.SetDisable(AT_FIRE + 2);
    g_SceAt.SetDisable(AT_DOOR);
    Sce()->exit();
}
