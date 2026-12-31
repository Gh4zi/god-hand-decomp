/* MATCH, 10 of 10. It waits for the decision (process/leads/asm_waitdma.md). The four nop of the game come from the assembler, which fills up a short loop. */
void cMoviePlayer::WaitDma() {
    __asm__ __volatile__(
        "sync\n"
        "0:\n"
        "bc0f 0b\n"
        "nop");
}
