/* main:0x29fde0. MATCH with the option. Needs the option -mvu0-use-vf0-vf15 (process/leads/vu0_option.md); without it the old form stays. */
void classCFILTER_TAG::clearSmall(int to) {
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE * to) / 32, DISPLAY_W / 128, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
}
