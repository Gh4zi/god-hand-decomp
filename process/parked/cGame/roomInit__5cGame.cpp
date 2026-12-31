/* roomInit__5cGame: 99.2%, complete. Only `li 2` (m_FrameRate) and `li 4` (m_Step) have $v0 and $v1 the other way round, and with it their order.
   Excluded: every order of the three statements, m_Step at any place of the last blocks (99.6% before Message->roomInit, but the store is early then), setters by value and by reference,
   local variables, the forms of the test behind it; permute.py, 5 minutes. Next: a second use of the 2 (a member in the space at 0x56A), which would give it the first register. */
void cGame::roomInit() {
    memset(Sys.m_StopFlag, 0, sizeof(Sys.m_StopFlag));
    memset(&Sys.m_StopFlag2, 0, sizeof(Sys.m_StopFlag2));
    memset(&Sys.m_Flag5ec, 0, 8);
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3) && bitCk(&Sys.m_Flag584, 9)) {
        Cockpit->m_Loading.m_MessNo = 0x3101;
    }
    if (!bitCk(&Sys.m_Flag584, 26)) {
        m_ContinueNum = 0;
    }
    if (Sys.m_RoomNo != 0x20 && !flagTest(Sys.m_Flag584, 7)) {
        while (!bitCk(&Sys.m_Flag584, 10)) {
            GlobalTask.sleep(1);
        }
        g_DataManager.setData(OBJ_ID_PL00, PlFile[0]);
        g_DataManager.setData(OBJ_ID_PL01, PlFile[1]);
        const PL_FILE_TBL *pTbl = PlFileTbl;
        for (int i = 1; pTbl->m_Id != OBJ_ID_NONE; i++) {
            g_DataManager.setData(pTbl->m_Id, PlFile[pTbl->m_No]);
            pTbl = &PlFileTbl[i];
        }
        bitOn(&Sys.m_Flag584, 7);
    }
    if (!flagTest(Sys.m_Flag584, 4)) {
        NowLoading->executeTask();
    }
    u8 costume = CoreSave.getCostumeNo();
    if (costume != CoreSave.getCostumeNoOld() || bitCk(&Sys.m_Flag584, 55) || flagTest(Sys.m_Flag584, 6)) {
        switch (costume) {
        default:
        case 0:
            loadPlayer((eObjId)0x100);
            break;
        case 1:
            loadPlayer((eObjId)0x102);
            break;
        case 2:
            loadPlayer((eObjId)0x105);
            break;
        case 3:
            loadPlayer((eObjId)0x10F);
            break;
        case 4:
            loadPlayer((eObjId)0x107);
            break;
        case 5:
            loadPlayer((eObjId)0x110);
            break;
        case 6:
            loadPlayer((eObjId)0x10E);
            break;
        case 7:
            loadPlayer((eObjId)0x111);
            break;
        }
        CoreSave.initCostumeNo(costume);
    }
    Sys.m_pPlayer = 0;
    Sys.m_pHair = 0;
    WorldTime.roomInit();
    g_Sce->setRoom();
    pCamWork->init();
    Snd.StartRoom();
    SaveLoad->init();
    while (!Movie.MoveEndCk()) {
        GlobalTask.sleep(1);
    }
    InitEspWork();
    InitEmitterWork();
    clearWork();
    RoomHeap.clear();
    loadRoomFile();
    allocObj(Sys.m_RoomNo);
    RelSys.loadRoom(Sys.m_RoomNo);
    g_Sce->roomLoad();
    Snd.InitRoom();
    g_CollisionManager.setup();
    EspSys.roomInit();
    cFilter_tag.roomInit();
    World_light_work.roomInit();
    cVram_work.roomInit();
    Cockpit->roomInit();
    g_DmgManage.init();
    g_CollSolidManage.init();
    searchEnvData();
    initScroll();
    g_CollScr.setData();
    HideModelMgr::g_Singleton.roomInit();
    createPlayer();
    bitOff(Sys.m_Flag58c, 102);
    bitOff(Sys.m_Flag5e4, 15);
    g_SaveManager->roomInit();
    Sys.m_Unknown5D4 = 20;
    cVram_work.loadStatic((void *)(Sys.m_pRoomHead[4] + (u32)Sys.m_pRoomHead), 1);
    SubScr->clearHistory();
    cFilter_tag.func_00299860();
    Font->roomInit();
    Message->roomInit();
    g_SceAt.roomInit();
    g_ActBtn.roomInit();
    Door.roomInit();
    if (Sys.m_RoomNo != 0x20) {
        g_EmManage.roomInit();
    }
    CoreSave.createSaveItem();
    if (!bitCk(Sys.m_Flag58c, 60)) {
        g_EmSet.roomInit();
        u32 no = 0;
        if ((CoreSave.m_pSave->m_Flag & 0x4000000) && (Sys.m_RoomNo == 0x4E || Sys.m_RoomNo == 0x4F)) {
            no = g_CasinoWork.getEntry().m_No + 8;
        }
        g_EmSet.setEmData(SearchData(Sys.m_pRoomData, "EMS", no));
    }
    if (!bitCk(Sys.m_Flag58c, 59)) {
        cOmSetParam omSet;
        omSet.setOmData(SearchData(Sys.m_pRoomData, "OMS", 0));
    }
    CamManager.setAreaData((u32)SearchData(Sys.m_pRoomData, "ACD", 0));
    g_Sce->roomInit();
    m_Path.init();
    if (!bitCk(Sys.m_Flag58c, 115)) {
        m_Path.setData(SearchData(Sys.m_pRoomData, "PFD", 0));
    }
    m_PathHeight = 0.5f;
    Sys.m_FrameRate = 2;
    m_Step = STEP_LOOP;
    if (!flagTest(Sys.m_Flag584, 4) && !bitCk(&Sys.m_Flag584, 8)) {
        NowLoading->exitTask();
    }
    bitOff(&Sys.m_Flag584, 4);
    bitOff(&Sys.m_Flag584, 8);
    World_light_work.Light_curent_set(0);
    Snd.ChangeRoomBgm();
    m_NoSubScrTime = 15;
    if (Sys.m_RoomNo != 0x20) {
        Getplayer()->m_MutekiTime = 30.0f;
    }
    if (bitCk(Sys.m_Flag58c, cSys::FLAG58C_E3) && bitCk(&Sys.m_Flag584, 9)) {
        Cockpit->m_Loading.m_MessNo = cCockLoading::MESS_NONE;
    }
    bitOff(&Sys.m_Flag584, 9);
    bitOff(&Sys.m_Flag584, 6);
    bitOff(&Sys.m_Flag584, 26);
    bitOff(&Sys.m_Flag584, 1);
    bitOff(&Sys.m_Flag584, 55);
    bitOff(&Sys.m_Flag584, 24);
    bitOff(&Sys.m_StopFlag2, 25);
}
