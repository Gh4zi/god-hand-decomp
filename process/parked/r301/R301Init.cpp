/* R301Init, 92.2%, 295 of 295 instructions; everything but the tests of the chain of flags is right. The game: the sign of the word (slti) is
   made once, in front of the second test, and that value goes into the third; bit 28 is made in front of the third, bit 27 in front of the
   fourth, each kept as 0 or 1; the fourth copies the first two values and joins the three with `and`, the fifth joins the same values again.
   Excluded: plain `flag & X` with && (one test with a mask, 285 instructions), bitCk with && (branches, 304), three bools at the top (286),
   bools declared in nested blocks in front of each test (93.6%, 289, no copies), the same with & and bitCk (92.9%, 291). Next idea: an inline
   function that gives the state of the room from the flags, or three small ones that each return `a && b`.
   First: g_RoomSave.ckFlag(n) of cRoomSave.h for all tests. setOl16(), an inline function of the room that sets the cOl16, is missing: write it again from the end of the fourth arm. */
void R301Init() {
    g_DataManager.loadWait(OBJ_ID_OMB2, RoomHeap, true);
    Room() = new cR301;
    g_SceAt.SetDisable(g_SceAt.getJumpPointAt(JUMP_NEXT));
    Sce()->taskExec(taskCountDead, -1);
    Room()->Initialize();
    u32 flag = g_RoomSave.m_pSave->m_Flag;
    if (!(flag & ROOM_FLAG_OPENING)) {
        displayScrollLayer(LAYER_3, false);
        setExitDoor(true, false);
        setCabinDoor(false, false);
        Sce()->taskExec(taskOpening, -1);
        g_SceAt.SetEnable(AT_4);
    } else if (!bitCk(&flag, ROOM_BIT_BATTLE)) {
        displayScrollLayer(LAYER_3, false);
        setExitDoor(false, false);
        setCabinDoor(false, false);
        Sce()->taskExec(taskBattle, -1);
        g_SceAt.SetEnable(AT_4);
    } else if (bitCk(&flag, ROOM_BIT_BATTLE) & !bitCk(&flag, ROOM_BIT_CANNON_GAME)) {
        displayScrollLayer(LAYER_3, true);
        setExitDoor(false, false);
        setCabinDoor(true, false);
        Sce()->taskExec(taskCannonGame, -1);
        g_SceAt.SetEnable(AT_4);
        Sce()->taskExec(taskCloseCabin, -1);
    } else if (bitCk(&flag, ROOM_BIT_BATTLE) & bitCk(&flag, ROOM_BIT_CANNON_GAME) & !bitCk(&flag, ROOM_BIT_KEY)) {
        displayScrollLayer(LAYER_3, true);
        displayScrollLayer(LAYER_MAST, false);
        displayScrollLayer(LAYER_MAST_BROKEN, true);
        CollScr().SetLayerCollEnable(LAYER_MAST, false);
        CollScr().SetLayerCollEnable(LAYER_MAST_BROKEN, true);
        setExitDoor(false, false);
        setCabinDoor(false, false);
        Sce()->taskExec(taskKeyEm, -1);
        g_SceAt.SetDisable(AT_4);
        setOl16();
    } else if (bitCk(&flag, ROOM_BIT_BATTLE) & bitCk(&flag, ROOM_BIT_CANNON_GAME) & bitCk(&flag, ROOM_BIT_KEY)) {
        displayScrollLayer(LAYER_3, true);
        displayScrollLayer(LAYER_MAST, false);
        displayScrollLayer(LAYER_MAST_BROKEN, true);
        CollScr().SetLayerCollEnable(LAYER_MAST, false);
        CollScr().SetLayerCollEnable(LAYER_MAST_BROKEN, true);
        setExitDoor(false, false);
        setCabinDoor(false, false);
        Sce()->taskExec(taskCabin, -1);
        g_SceAt.SetDisable(AT_4);
        setOl16();
    }
    setDropItems();
    cOm4f *lever = (cOm4f *)objbaseArray.SearchOM("lever1");
    if (lever) {
        lever->setOpenCloseRot(0.17453292f, -PI / 2.0f);
        if (!(g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_CANNON_GAME)) {
            lever->setLock(false);
            lever->setCloseFix();
            if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_LEVER_SAVE) {
                setCabinDoor(false, false);
                g_SceAt.SetDisable(AT_CLOSE_CABIN);
            }
        } else {
            lever->setLock(false);
            lever->setOpenFix();
            lever->setLock(true);
        }
    }
    g_SceAt.AtDataSet_exec(AT_MESSAGE_0, -1, (void *)taskMessage, 0, AREA_TRG_NONE);
    g_SceAt.AtDataSet_exec(AT_MESSAGE_1, -1, (void *)taskMessage, 0, AREA_TRG_NONE);
    getCockpit()->m_MiddleBoss.roomInit();
    bitOff(Sys.m_Flag5ec, 31);
}
