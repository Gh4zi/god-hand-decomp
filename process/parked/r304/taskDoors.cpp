/* r304 0xC20 taskDoors, 99.2%, 260 of 260 instructions (95.0% with SaveManager()->setCheckPoint). All registers are right, only the load of g_SaveManager stands in front of the last two stores into ang, the game has
   it in the delay slot of the call. So the pointer is neither loaded like a plain one nor through the reference: next idea, an
   inline function between them (a check point with a position and an angle) that takes the angle by value or by reference.
   Tried: that function with pointers, references or the angle as a number, and a getter that returns the pointer: 99.2% at best, the same four places.
   Excluded: ang at the top, ang.set, a temporary, a local pointer, the wait written with break.
   Calculated: the place of the load is right with SaveManager()->; then only the register of the upper half of g_SaveManager's address is missing ($s3; g_EmManage takes it):
   priority 31.2 (3 refs, length 96) against 31.6 of g_EmManage (r297, 6 refs, length 380). A length of 94 is enough: one instruction less between the first wait and the
   load, as the compiler counts before it gives registers, or one more in the life of g_EmManage. Without effect on it: four forms of the wait, five of ang, onFlag / bitOn, the call or
   getCenterPos + SetDisable in an inline function. Next: the form of the uses of g_EmManage behind it (the enemy given to SeCall). */
static void taskDoors() {
    if (!bitCk(&Sys.m_Flag5ec, NO5EC_CHECK_POINT)) {
        while (g_RoomSave.getFree(FREE_DEAD_NUM) < DOORS_DEAD_NUM) {
            Sce()->sleep(1);
        }
        g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_DOORS;
        cVec pos;
        g_SceAt.SetEnable(AT_CHECK_POINT);
        g_SceAt.getCenterPos(AT_CHECK_POINT, pos);
        g_SceAt.SetDisable(AT_CHECK_POINT);
        cVec ang(0.0f, -85.0f * PI / 180.0f, 0.0f);
        g_SaveManager->setCheckPoint(false, &pos, &ang);
    }
    Sce()->sleep(5);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    {
        cEmWrap em0(19);
        g_EmSet.setEm(em0.m_No);
        Room()->m_EmNum++;
        cEmWrap em1(23);
        g_EmSet.setEm(em1.m_No);
        Room()->m_EmNum++;
        setDoorA(true, true);
        cVec pos;
        g_SceAt.getCenterPos(AT_DOOR_A, pos);
        em0.setGoto(pos, EM00_GOTO_4, 0, 60.0f);
        em1.setGoto(pos, EM00_GOTO_4, 0, 60.0f);
        em0.SetKeepPos(pos);
        em0.setSuspend(false);
        em1.SetKeepPos(pos);
        em1.setSuspend(false);
        Snd.SeCall(SE_BLK_2, 50, *g_EmManage.GetEm(em0.m_No), 0, 0, 0, 0);
        Sce()->setCam("A00");
        Sce()->waitCam();
    }
    {
        cEmWrap em0(0);
        g_EmSet.setEm(em0.m_No);
        Room()->m_EmNum++;
        setDoorB(true, true);
        cVec pos;
        g_SceAt.getCenterPos(AT_DOOR_B, pos);
        em0.setGoto(pos, EM00_GOTO_4, 0, 60.0f);
        em0.SetKeepPos(pos);
        em0.setSuspend(false);
        Snd.SeCall(SE_BLK_2, 52, *g_EmManage.GetEm(em0.m_No), 0, 0, 0, 0);
        Sce()->setCam("A01");
        Sce()->waitCam();
    }
    cEmWrap em0(3);
    g_EmSet.setEm(em0.m_No);
    em0.StartAction();
    Room()->m_EmNum++;
    cEmWrap em1(1);
    g_EmSet.setEm(em1.m_No);
    em1.StartAction();
    Room()->m_EmNum++;
    cEmWrap em2(2);
    g_EmSet.setEm(em2.m_No);
    em2.StartAction();
    Room()->m_EmNum++;
    cEmWrap em3(6);
    g_EmSet.setEm(em3.m_No);
    em3.StartAction();
    Room()->m_EmNum++;
    Sce()->endSoftEvent();
    Sce()->exit();
}
