/* MATCH, 25 of 25, with ExitHandler() below. It waits for the decision about this macro (process/leads/asm_exit_handler.md). */
#define ExitHandler() __asm__ __volatile__("sync\n ei")

int TimerHandler(int cause) {
    TimerCount++;
    if (Sys.isType578()) {
        func_002CA690(&Snd);
    }
    *T0_MODE |= 0x400;
    ExitHandler();
    return 0;
}
