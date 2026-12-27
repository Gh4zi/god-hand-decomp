/* taskBattle (0xFB0, 2,132 bytes), 95.5%: same operations, 25 places with other registers or stack slots.
   Open: the address of humans[] is spilled to the last of six slots (0xC4) in the game, here to the first (0xB0), and "2" (humans[0])
   is stored before "1" and "0": in the game its pseudo register is made later than those of the other arrays.
   Proven by loops.py: the loop needs 210 or more instructions for loop.c, so that 0.0f and the numbers 3 and 4 stay inside; e6() is only a stand-in that
   adds them (the test of a flag of the room goes through several inline functions that return bool). m_Time is counted by an inline function.
   Calculated (gcse.py, loops.py): the place of humans[] comes last only with a table of 309 or 359 (614 to 617 or 714 to 717 instructions). With `bool` through four plain inline
   functions (614, table 309) all places are right, 96.6%; then the loop has 204 instructions and 210 are needed: 6 to 10 more in the loop, as many fewer behind it.
   512 mixtures of the depth of the test in the first loop, in the `if` and behind the loop were tried: none has both.
   Excluded: goto, do, for, the tests in one ||, the order of the two arrays, humans[i] through a pointer or a reference. */
static inline bool ckEv3(int no) { return ckEventFlag(no); }
static inline void subTime2(f32 rate) { Room()->m_Time -= rate; }
static inline bool c3(int no) { return ckEv3(no) == true; }
static inline bool e6(int no) { bool r = c3(no) == true; return r == true; }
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
            if (!e6(4)) {
                ems[i].setMutekiTimer(5.0f);
            }
        }
        subTime2(rate);
        if (Room()->m_Time < 0.0f) {
            break;
        }
        if (num >= 2) {
            break;
        }
        if (e6(1) && e6(2) && e6(3)) {
            break;
        }
        if (!e6(4)) {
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
    if (e6(1) && e6(2) && e6(3)) {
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
