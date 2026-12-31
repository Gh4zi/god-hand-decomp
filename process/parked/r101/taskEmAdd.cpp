/* r101 0x1698 taskEmAdd, 92.4%, 92 of 92 instructions, only registers: the addresses of em1, em2, em3 are set in front of the
   waiting loop in $s0, $s3, $s4 in the game, here in $s4, $s0, $s3 (em1 is given a register last, it should be the first).
   Excluded: the flag with bitOn, the array before the loop, the maximum as ?: or if, int or u32 num, i at the top, a block around the
   second half, the wait as while (1) with break. Next idea: tools/lreg.py on these three; permute.py found nothing honest in 5 minutes
   (with a num of one byte 97.8%, so the length of the life of num decides).
   It does not compile alone: EM_ADD_MAX (the highest number, a constant of the room) is missing in r101.cpp. */
static void taskEmAdd() {
    Sce()->sleep(1);
    while (g_SceAt.isHit(AT_EM_ADD, SCE_HIT_0) != 1) {
        Sce()->sleep(1);
    }
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_EM_ADD;
    cEmWrap em0(18);
    cEmWrap em1(20);
    cEmWrap em2(19);
    cEmWrap em3(21);
    cEmWrap *ems[] = {&em0, &em1, &em2, &em3};
    u32 num = g_RoomSave.getFree(FREE_DEAD_NUM);
    if (num >= EM_ADD_MAX) {
        num = EM_ADD_MAX;
    }
    for (u32 i = 0; i < num; i++) {
        g_EmSet.setEm(ems[i]->m_No);
        Room()->m_EmNum++;
    }
    Sce()->exit();
}
