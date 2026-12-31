/* taskGuard of r103 (0x258): matches with -mvu0-use-vf0-vf15 in this plain form. The form in src/modules/r103.cpp (Flag5ec() at the second test, bitGet at
   the others) was fitted to the compiler without the option and is lost with it: put this text in its place in the same landing, and take Flag5ec() out. */
static inline bool ckFlag5ec(int no) { return bitCk(&Sys.m_Flag5ec, no); }
static void taskGuard() {
    while (1) {
        if (!ckFlag5ec(NO5EC_PAIR_1)) {
            cEmWrap em0(2);
            cEmWrap em1(3);
            em0.setMutekiTimer(20.0f);
            em1.setMutekiTimer(20.0f);
            em0.setLockOff(true);
            em1.setLockOff(true);
        }
        if (!ckFlag5ec(NO5EC_PAIR_2)) {
            cEmWrap em0(6);
            cEmWrap em1(7);
            em0.setMutekiTimer(20.0f);
            em1.setMutekiTimer(20.0f);
            em0.setLockOff(true);
            em1.setLockOff(true);
        }
        if (!ckFlag5ec(NO5EC_PAIR_3)) {
            cEmWrap em0(4);
            cEmWrap em1(5);
            em0.setMutekiTimer(20.0f);
            em1.setMutekiTimer(20.0f);
            em0.setLockOff(true);
            em1.setLockOff(true);
        }
        if (ckFlag5ec(NO5EC_PAIR_4)) {
            break;
        }
        cEmWrap em0(0);
        cEmWrap em1(1);
        em0.setMutekiTimer(20.0f);
        em1.setMutekiTimer(20.0f);
        em0.setLockOff(true);
        em1.setLockOff(true);
        g_Sce->sleep(1);
    }
    g_Sce->exit();
}
