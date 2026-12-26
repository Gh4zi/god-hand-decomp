/* the address of Sys + 0x10 is written directly in the game, ours goes through Sys */
void cMcSys::End() {
    if (m_Flag & FLAG_STICK) {
        Sys.m_Pad[0].m_StickToCross = 0;
    }
    ReleseIdData();
    Sys.m_Flag584 &= ~0x4000;
}
