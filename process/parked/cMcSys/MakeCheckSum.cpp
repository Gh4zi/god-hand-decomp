/* 35%: the address of the end is copied once more before the loop, and the loop has a nop */
u64 cMcSys::MakeCheckSum(GH_SAVE_WORK *pSave) {
    u64 sum = 0x9BE6FA3B72AFDA1DUL;
    u64 *p = (u64 *)pSave;
    u64 *pEnd = (u64 *)((u8 *)pSave + GH_SAVE_WORK::CHECK_SIZE);
    while (p < pEnd) {
        sum ^= *p++;
    }
    return sum;
}
