/* main:0x29e8e0. 61.7%, 939 of 955 instructions; the packets behind the palette are right, the open part is the loop over the 256 colours: FilClutDepth[i - 1] is loaded three times (srl 25; lbu +3; lw), and what follows the
   first load begins a new block (the address is calculated again); near, far and pCamWork are loaded in the loop although nothing in it stores to them; the srl 25 has no
   use left. So a test of alpha stood there whose body was a call or a store and which the compiler dropped after flow. A printf behind (alpha > 0x80) is not
   dropped, and the .rodata of the file has no string for it. Next: int alpha and a test for below zero; a body without a string. */
/* GUESS: the name. The distance from the camera that belongs to a depth of the Z buffer */
static inline f32 calcDepthDist(const cCamera *pCam, int depth) {
    f32 zMax = 2031585.0f / (2.0f * pCam->m_Fov) * 2.0f;
    f32 a = -(zMax * 0.1f - 600.0f) / (600.0f - 0.1f);
    f32 b = (zMax - 1.0f) * 600.0f * 0.1f / (600.0f - 0.1f);
    return b / ((depth << 5) - a);
}

void classCFILTER_TAG::drawDepthBlur() {
    u32 clut[256];
    cSys *pSys = &Sys;
    u32 frame;
    u32 disp;

    if (pSys->m_FrameNo & 1) {
        frame = 0xE00;
        disp = 0;
    } else {
        frame = 0xE00;
        disp = 0;
    }
    for (int i = 256; i; i--) {
        u32 color = FilClutDepth[i - 1];
        u32 alpha = (color >> 24) / 2;
        f32 dist = calcDepthDist(CamWork(), 0xE0 - (color >> 24));
        f32 nearDist = m_Work.field_0x008;
        f32 farDist = m_Work.field_0x00c;
        if (nearDist < dist) {
            f32 rate = (dist - nearDist) * (128.0f / (farDist - nearDist));
            alpha = (rate < 0.0f ? 0 : (int)rate) + 1;
            if (alpha > 0x80) {
                alpha = 0x80;
            }
        } else {
            alpha = 0;
        }
        clut[i - 1] = (color & 0xFFFFFF) | alpha << 24;
    }
    endGif();
    loadClut(0x1C04, clut);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(1, 1, 0x3F0, 0, 0x3F0, 0));
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, 0, 0xFFFFFF));
    addReg(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    addReg(SCE_GS_TEX1_2, 0);
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(disp, DISPLAY_TEX_W / 64, 0x1B, 9, DISPLAY_TEX_TW, 1, 1, 0x1C04, 0, 0, 0, 1));
    for (int i = 0; i < DISPLAY_W / 128; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_TEX_W * 16 + 8, DISPLAY_PIC_H * 16 + 8));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, 0, 0xFF000000));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(0xF8, 0xA, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(frame, DISPLAY_W / 64, 0, 9, DISPLAY_TEX_TW, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W * 16 + 8, DISPLAY_H * 16 + 8));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE) / 32, DISPLAY_W / 128, 0, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(0xF8, 0xA, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 128, 0, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
        addReg(SCE_GS_UV, SCE_GS_SET_UV(0, 0));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W / 2 * 16, FILTER_H * 16));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, 0, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(0xF8, 0xA, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE, DISPLAY_W / 128, 0, 8, FILTER_TH, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H - 1));
        addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
        addReg(SCE_GS_UV, SCE_GS_SET_UV(0, 0));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W / 2 * 16, FILTER_H * 16));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + FILTER_H) * 16, 0xFFFF));
    }
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, 0, 0xFF000000));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 128, 0, 8, FILTER_TH, 1, 1, 0x1C04, 0, 0, 0, 1));
    for (int i = 0; i < DISPLAY_W / 32; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(16, 16));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W / 2 * 16 + 16, FILTER_H * 16 + 16));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
}
