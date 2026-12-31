/* main:0x29e8e0. 71.7%, 948 of 955 instructions. The palette loop is solved: a test of alpha whose two arms are dead at
   flow, an (u32) conversion of a float in one of them (its call makes the loop pass count with 64 in place of 128, so 0xE0, 2031585.0f and pCamWork stay inside) and ftou(rate) + 1.
   What stands in these arms is not known, only that they are dead. calcDepthDist is in the source. Open: a variable of the function that is 0 in front of the palette loop
   (sw $zero, 0x400($sp)) and never read. Measured in drawDepthBlur: a value that only the combine pass folds to 0 gives this store, the frame and the second use of pSys (addiu %lo(Sys));
   the stand-in is x = *(u8 *)&pSys->m_Flag5e4[0] & 0x100, NOT the game's expression, which is unknown. Excluded: u8 x = m_Flag5e4[0] & 0x20000000 (the front end folds it at once, nothing
   is left of it); x tested in the palette loop (x gets a register there: daddu, no sw). Tested at the end of the function with two dead arms one lw of x is too much.
   Still open besides: DISPLAY_H and DISPLAY_TEX_W get $s7 and $fp here; the game makes them anew each time and has 0x800 and 0xFFFF << 32 there.
   Next: a member of cSystem read as a byte or a half word whose test is always false; where its result is used. */
/* needs fpu.h */
/* a number below zero gives 0 */
static inline u32 ftou(f32 x) {
    return x < 0.0f ? 0 : ftoi(x);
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
u32 x = *(u8 *)&pSys->m_Flag5e4[0] & 0x100;
    for (int i = 256; i; i--) {
u32 alpha = (FilClutDepth[i - 1] >> 24) / 2;
f32 rate;
if (alpha) { alpha = (u32)rate; } else { alpha = 0x80; }
alpha = 0;
        f32 dist = calcDepthDist(CamWork(), (0xE0 - (FilClutDepth[i - 1] >> 24)) << 5);
        f32 nearDist = m_Work.field_0x008;
        f32 farDist = m_Work.field_0x00c;
        if (nearDist < dist) {
            rate = (dist - nearDist) * (128.0f / (farDist - nearDist));
            alpha = ftou(rate) + 1;
            if (alpha > 0x80) {
                alpha = 0x80;
            }
        }
        clut[i - 1] = (FilClutDepth[i - 1] & 0xFFFFFF) | alpha << 24;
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
    if (x) {
        frame = 0;
    } else {
        disp = 0;
    }
}
