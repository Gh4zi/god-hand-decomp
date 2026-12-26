/* main:0x2a0c60. 82%, 289 of 290 instructions. One cause, shared by all filters that draw into the big picture (0x29ac10, 0x29bab8, 0x29e2c0, 0x29e8e0, 0x2a10e8, 0x2a1640,
   0x2a1bf8, 0x2a39a8, Filter_main): frame (0xE00) stands in a saved register or on the stack in the game, although it never changes (li $s4, 0xE00; or $a2, $s4; srl $a2, $s4, 5);
   here the compiler puts the number in its place. Excluded: int, u32, an array or structure with one member, a union, an inline function that chooses it, a test that is always true,
   0 + 0xE00, 0x70 * 32, the literal. Next: what keeps a number in a register, seen from FILTER_FRAME = 0 in 0x299de0 (on the stack too).
   FilClutFlag1 is the table at 0x3C1B00; SCE_GS_SET_XYOFFSET(x, y) is x | y << 32. */
void classCFILTER_TAG::func_002A0C60() {
    u32 frame = 0xE00;

    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 64, 0, 0));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(0xF8, 0xA, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(0, 0, 0x3F0, 0, 0x3F0, 0));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(frame, DISPLAY_W / 64, 0, 9, DISPLAY_TEX_TW, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, 0);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
    addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
    addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 16 + 9));
    addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    endGif();
    loadClut(0x1C04, FilClutFlag1);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, 0, 0xFF000000));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 64, 0x1B, 9, DISPLAY_TEX_TW, 0, 1, 0x1C04, 0, 0, 0, 1));
    addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
    addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
    addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 9, DISPLAY_H * 16 + 9));
    addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
}
