/* taskBattle (r601 0xFB0, 2,132 bytes), with -mvu0-use-vf0-vf15: 97.37%, 533 of 533 instructions, all registers right, only 14 places with other stack slots.
   This is the plain text: ckEventFlag(n) alone, the stand-ins that only made the loop longer for T = 64 are gone. (Without the option it is worse.)
   Stuck: the slot of the address of humans[] (sp+0x10) is the first of six (0xB0), in the game the last (0xC4); the other five keep their order.
   Calculated from tools/gcse.py: the pass has 542 instructions, table of 273, sp+0x10 at 171. It comes last with a table of 271 (538 to 541 instructions: one to four fewer)
   or of 277 (550 to 553: eight to eleven more).
   No effect on the score: num > 1, the two tests of the end joined in one ||. bitTest(Sys.m_Flag5ec, 27) in place of ckEventFlag(4): 78%.
   Not compared yet: no local `no`, u32 i, alive[i] = !ckEventFlag(i + 1), one local for the player, the position given to setPlayerPos directly, a reference for getPos(), onFlag(0),
   the time as `(m_Time -= rate) < 0.0f`. Count each with gcse.py first. */
static void taskBattle() {
    g_SceAt.SetDisable(AT_BATTLE);
    Sce()->waitEventStartOk();
    Snd.SeStop(Room()->m_WheelSe);
    Room()->m_WheelSe = SND_ID_0;
    if (Room()->m_pWheel) {
        bitOff(Room()->m_pWheel->m_OmFlag, 6);
    }
    Event.playStartWait(0x60);
    if (Room()->m_pWheel) {
        bitOn(Room()->m_pWheel->m_OmFlag, 6);
    }
    Sce()->sleep(10);
    bitOn(Sys.m_Flag5ec, BIT_BATTLE);
    Room()->m_Time = 14400.0f;
    while (1) {
        int num = 0;
        f32 rate = g_EmManage.GetSpeedRate();
        cEmWrap ems[] = {0, 1};
        cEmWrap humans[] = {2, 3, 4};
        for (int i = 0; i < 2; i++) {
            if (ems[i].isDead()) {
                num++;
            }
            if (!ckEventFlag(4)) {
                ems[i].setMutekiTimer(5.0f);
            }
        }
        Room()->m_Time -= rate;
        if (Room()->m_Time < 0.0f) {
            break;
        }
        if (num >= 2) {
            break;
        }
        if (ckEventFlag(1) && ckEventFlag(2) && ckEventFlag(3)) {
            break;
        }
        if (!ckEventFlag(4)) {
            for (int i = 0; i < cR601::HUMAN_NUM; i++) {
                int no = i + 1;
                Room()->m_HumanTime[i] -= rate;
                if (Room()->m_HumanTime[i] <= 0.0f && !ckEventFlag(no) && !humans[i].isDead()) {
                    humans[i].StartEscape();
                    onEventFlag(no);
                    startEscape(&humans[i]);
                }
            }
        }
        Sce()->sleep(1);
    }
    if (ckEventFlag(1) && ckEventFlag(2) && ckEventFlag(3)) {
        cEmWrap ems[] = {0, 1};
        for (u32 i = 0; i < 2; i++) {
            if (!ems[i].CkActive()) {
                ems[i].setGoto(ems[i].getPos(), EM00_GOTO_6, 0, 999999.9f);
            }
        }
    }
    {
        cEmWrap ems[] = {0, 1, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 19, 21, 20};
        waitEmDead(ems, 15);
    }
    waitDevil();
    bool alive[cR601::HUMAN_NUM] = {true, true, true};
    for (int i = 0; i < cR601::HUMAN_NUM; i++) {
        if (ckEventFlag(i + 1)) {
            alive[i] = false;
        }
    }
    if (alive[0] || alive[1] || alive[2]) {
        Sce()->waitEventStartOk();
        Snd.SeStop(Room()->m_WheelSe);
        Room()->m_WheelSe = SND_ID_0;
        if (Room()->m_pWheel) {
            bitOff(Room()->m_pWheel->m_OmFlag, 6);
        }
        SetEv61HumanAlive(alive[0], alive[1], alive[2]);
        Event.playStartWait(0x61);
        if (Room()->m_pWheel) {
            bitOn(Room()->m_pWheel->m_OmFlag, 6);
        }
        cEmWrap humans[] = {2, 3, 4};
        for (int i = 0; i < cR601::HUMAN_NUM; i++) {
            humans[i].release();
        }
        cVec itemPos[] = {
            cVec(-65.85f, -152.32f, -4.35f),
            cVec(-69.36f, -152.32f, -2.92f),
            cVec(-68.27f, -152.32f, -4.51f)
        };
        u32 itemId[] = {0xA67, OBJ_ID_ITEM_GOLD_2000, OBJ_ID_ITEM_3D1};
        for (int i = 0; i < cR601::HUMAN_NUM; i++) {
            if (alive[i]) {
                cOmItem *item = (cOmItem *)CreateObj(OBJ_ID_ITEM_3DA, OBJ_ID_NONE);
                if (item) {
                    item->Initialize();
                    item->setPos(itemPos[i]);
                    item->m_DropItem = itemId[i];
                }
            }
        }
        cVec pos(-71.91f, -152.68f, -8.72f);
        setPlayerPos(pos, 0.72f);
        ((pl00 *)Getplayer())->reset();
        ((pl00 *)Getplayer())->clearMotionCam(0, 1);
    }
    cEmWrap ems[] = {15, 16, 17, 18};
    for (u32 i = 0; i < 4; i++) {
        g_EmSet.setEm(ems[i].getNo());
    }
    Sce()->sleep(1);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EVENT;
    SaveManager()->setCheckPoint(false, 0, 0);
    g_CollScr.SetCollEnable("EX_WAL01", false);
    setGate(GATE_OPEN);
    Sce()->exit();
}
