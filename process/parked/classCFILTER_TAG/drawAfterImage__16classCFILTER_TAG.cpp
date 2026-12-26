/* main:0x29f7d8. 93.7%, 190 of 190 instructions. Only the FRAME: the game puts 0x70 into $a2 first and ORs the width and the mask to it, here the width is in $a2.
   Excluded: frame as int, u32, / 32 or 0x70, inline functions with int, u32 and u64 parameters. The literal 0x70 is folded with the mask (188 instructions).
   Next: the filters that have FRAME with the same mask and frame in a register. */
void classCFILTER_TAG::drawAfterImage() {
    u32 frame = 0xE00;

    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, 0, 0xFF000000));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 2, 1, m_Work.field_0x010));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(DISPLAY_PAGE, DISPLAY_TEX_W / 64, DISPLAY_PSM, 9, DISPLAY_TEX_TH, 0, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_TEX_W - 1, 0, DISPLAY_PIC_H - 1));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(0xF8, 0xA, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    for (int i = 0; i < DISPLAY_W / 32; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(0, 0));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_TEX_W * 16, DISPLAY_PIC_H * 16));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
}
