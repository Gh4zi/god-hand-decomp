/* func_000007F8 (taskBattle1), r600.
   98.5%: only the places of two spilled addresses are swapped: that of `second` is at 0x90, needs 0x94, that of `others` at 0x94, needs 0x90.
   Excluded: other forms of the loops, tests and flags, m_No in place of getNo() (95%), the arrays declared in another order, permute.py for 5 minutes.
   Next: tools/gcse.py for the order in which the two addresses are found. */
#include "../../../src/modules/r600.cpp"

extern "C" void func_000007F8(void) {
    while (!g_SceAt.isHit(AT_BATTLE_1, SCE_HIT_0)) {
        Sce()->sleep(1);
    }
    g_SceAt.SetDisable(AT_BATTLE_1);
    cEmWrap first[] = {0, 1};
    cEmWrap second[] = {2, 3};
    cEmWrap others[] = {4, 6, 15, 16};
    for (int i = 0; i < 2; i++) {
        if (!first[i].CkActive()) {
            first[i].StartAction();
            first[i].setGoto(first[i].getPos(), EM00_GOTO_2, 0, 999999.9f);
        }
    }
    while (1) {
        int num = 0;
        for (int i = 0; i < 2; i++) {
            if (first[i].isDead()) {
                num++;
            }
        }
        if (num >= 2 || g_SceAt.isHit(AT_DOOR, SCE_HIT_0)) {
            break;
        }
        Sce()->sleep(1);
    }
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BATTLE_2) {
        Sce()->exit();
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Snd.SeCall(SE_BLK_2, 50, -1, -1, 0, 0);
    Room()->m_pDoor->setOpen();
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_DOOR;
    for (u32 i = 0; i < 2; i++) {
        second[i].setSuspend(false);
        g_EmSet.setEm(second[i].getNo());
        second[i].setGoto(second[i].getPos(), EM00_GOTO_2, 0, 999999.9f);
    }
    for (u32 i = 0; i < 4; i++) {
        others[i].setSuspend(false);
    }
    Sce()->setCam("A01");
    Sce()->waitCam();
    Sce()->endSoftEvent();
    ReleaseObj(Room()->m_pDoor);
    cEmWrap ems[] = {0, 1, 2, 3, 4, 6};
    while (1) {
        u32 num = 0;
        for (u32 i = 0; i < 6; i++) {
            if (ems[i].isDead() || g_SceAt.AtHitCheckNo(ems[i].getPos(), AT_BATTLE_2_EM)) {
                num++;
            }
        }
        if (num >= 6) {
            break;
        }
        Sce()->sleep(1);
    }
    cEmWrap human0(15);
    cEmWrap human1(16);
    if (!human0.isDead()) {
        human0.SetEscPos(human0.getPos());
        human0.StartEscape();
        Room()->m_Mess[0].m_MessNo = 0x1004;
        Room()->m_Mess[0].m_EmNo = 15;
        setHmMess(&Room()->m_Mess[0]);
    }
    if (!human1.isDead()) {
        human1.SetEscPos(human1.getPos());
        human1.StartEscape();
        if (!human0.isDead()) {
            Room()->m_Mess[1].m_MessNo = 0x1005;
        } else {
            Room()->m_Mess[1].m_MessNo = 0x1004;
        }
        Room()->m_Mess[1].m_EmNo = 16;
        setHmMess(&Room()->m_Mess[1]);
    }
    Sce()->exit();
}
