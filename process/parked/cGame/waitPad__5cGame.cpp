/* waitPad__5cGame: 71%, all but the end of the loop. The game has lui Sys+0x5E0 in front of the loop with the constants that loop.c moves out of it ($s5), so the block
   after the loop (m_StopFlag2 = stop, MESS_NONE, sleep) stood inside the loop, behind the test, once; ours takes it from the pointer of Sys that the test has.
   Excluded: the block in the loop with break or return (the test is not moved to the end then), while (1) with break, an inline function for the test, a flag.
   Next: a form in which expand_end_loop moves the test but the block stays in the loop. */
void cGame::waitPad() {
    if (flagTest(Sys.m_Flag584, 3) || bitCk(Sys.m_Flag5e4, 27) || bitCk(Sys.m_Flag5e4, 29) || bitCk(Sys.m_Flag5e4, 30) ||
        bitCk(Sys.m_Flag5e4, 25) || bitCk(Sys.m_Flag5e4, 62)) {
        return;
    }
    if (Sys.m_RoomNo == 0x20 || Game.m_Step != STEP_LOOP || Sys.m_Pad[0].m_Connected) {
        return;
    }
    u32 stop = Sys.m_StopFlag2;
    Cockpit->m_Mess.SetMessNo(0x3007, 256.0f, 220.0f, 0);
    bitOn(&Sys.m_StopFlag2, 25);
    bitOn(&Sys.m_StopFlag2, 17);
    while (1) {
        if (Sys.m_Language == cSys::LANGUAGE_JP) {
            if (Sys.m_Pad[0].m_Push & 0x20) {
                break;
            }
        } else {
            if (Sys.m_Pad[0].m_Push & 0x40) {
                break;
            }
        }
        Cockpit->move();
        Cockpit->trans();
        f32 pos[4][4];
        GP_INFO info;
        memset(&info, 0, sizeof(info));
        info.m_Flag |= GP_INFO::TEST;
        info.m_Test = SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1);
        pos[0][0] = pos[1][0] = 0.0f;
        pos[0][1] = pos[2][1] = 0.0f;
        pos[2][0] = pos[3][0] = DISPLAY_WF;
        pos[1][1] = pos[3][1] = DISPLAY_HF;
        pos[0][2] = pos[1][2] = pos[2][2] = pos[3][2] = 65535.0f;
        pos[0][3] = pos[1][3] = pos[2][3] = pos[3][3] = 1.0f;
        Gp_draw_poly4(pos, 0x80000000, 1, &info, OT_TYPE_6, 5);
        GlobalTask.sleep(1);
    }
    Sys.m_StopFlag2 = stop;
    Cockpit->m_Mess.m_MessNo = cCockMess::MESS_NONE;
    GlobalTask.sleep(1);
}
