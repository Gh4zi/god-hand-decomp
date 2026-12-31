/* MATCH, 84 of 84, with ExitHandler() below. It waits for the decision about this macro (process/leads/asm_exit_handler.md).
   TimerReset must become `volatile int`, here and in cMovie.cpp; func_002CA690 gets &Snd (cSnd.cpp declares it without an argument). */
#define ExitHandler() __asm__ __volatile__("sync\n ei")

int VSyncHandler(int cause) {
    VSyncCount++;
    if (!Sys.isType578()) {
        if (DispPacketReady && !sceDmaSync(SCE_DMA_GIF, 1, 0) && VSyncCount >= Sys.m_FrameRate) {
            sceDmaSend(SCE_DMA_GIF, DispPacket);
            DispPacketReady = 0;
        }
        func_002CA690(&Snd);
    } else {
        /* the number is read and not used */
        if (DispPacketReady && !sceDmaSync(SCE_DMA_GIF, 1, 0) && VSyncCount >= 0) {
            sceDmaSend(SCE_DMA_GIF, DispPacket);
            DispPacketReady = 0;
        }
        if (*(volatile int *)&TimerReset) {
            *(volatile int *)&TimerReset = 0;
            *T0_COUNT = 0;
        }
    }
    Sys.m_Field = *GS_CSR >> 13 & 1;
    ExitHandler();
    return 1;
}
