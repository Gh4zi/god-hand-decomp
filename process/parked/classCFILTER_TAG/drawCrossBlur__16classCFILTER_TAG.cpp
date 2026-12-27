/* main:0x29bab8. 95.6%, 1261 of 1261 instructions. All that is left comes from the loop with addSt: the game takes 0x800 ($s6) and 0xFFFF << 32 ($s5)
   out of it in the second run of the loop pass (they stand behind the start value 63), ours leaves them in (tools/loops.py: 82, then 74 instructions; the game's
   second run must have 61 at most, or a longer life). DISPLAY_HF then gets no saved register. The other differences (temporaries of DISPLAY_H, FILTER_SIZE) follow.
   Excluded: spreadSmall as an inline function (its constants are not shared: +54 instructions); the macro is right.
   Next: another form of the four values of addSt or of the coordinates, in variants for tools/loops.py. */
/* GUESS: the name. A small picture over itself, moved by x and y and weaker with the distance */
#define SPREAD_SMALL(from, to, x, y, dist) \
    copySmall(from, to); \
    alpha = (u32)(powf(0.95f, dist) * 128.0f); \
    m_IsLarge ^= 1; \
    addSmall(from, to, x, y, alpha)

void classCFILTER_TAG::drawCrossBlur() {
    CLUT_COLOR_SET_WORK set;
    cSys *pSys = &Sys;
    u32 frame;

    if (pSys->m_FrameNo & 1) {
        frame = 0xE00;
    } else {
        frame = 0xE00;
    }
    f32 q = 1.0f;
    m_IsLarge = 0;
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, 0, 0));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(2, 2, 2, 0, 0));
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(0xF8, 0xA, 1));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 1, DISPLAY_H - 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(frame, DISPLAY_W / 64, 0, 9, DISPLAY_TEX_TW, 1, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    addReg(SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(0, 0, 0, 0, *(u32 *)&q));
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    for (int i = 0; i < DISPLAY_W / 128; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, FILTER_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W * 16 + m_IsLarge * 18), (u32)(DISPLAY_H * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + DISPLAY_H / 2) * 16, 0xFFFF));
    }
    m_IsLarge ^= 1;
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME((FILTER_ADDR + FILTER_SIZE) / 32, DISPLAY_W / 128, 2, 0x3FFF));
    addReg(SCE_GS_XYOFFSET_2, SCE_GS_SET_XYOFFSET((0x800 - DISPLAY_W / 2) * 16, (0x800 - DISPLAY_H / 2) * 16));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, 0x1FF, 0, 0x1FE));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H * 2));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR, DISPLAY_W / 128, 2, 8, FILTER_TH + 1, 1, 1, 0, 0, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 32, i * 32 + 31, 0, FILTER_H * 2 - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(8, 8));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + 8) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV(DISPLAY_W / 2 * 16 + 9, FILTER_H * 2 * 16 + 9));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 + 8) * 16, (DISPLAY_TOP + FILTER_H + FILTER_H) * 16, 0xFFFF));
    }
    set.m_ColorNum = 3;
    set.m_Color[0].rgba = 0;
    set.m_Color[1].rgba = 0;
    set.m_Color[2].rgba = 0xFFFFFFFF;
    set.m_ColorPos[0] = 0;
    set.m_ColorPos[1] = 200;
    set.m_ColorPos[2] = 255;
    set.m_AlphaNum = 3;
    set.m_Alpha[0].rgba = 0;
    set.m_Alpha[1].rgba = 0;
    set.m_Alpha[2].rgba = 0xFFFFFFFF;
    set.m_AlphaPos[0] = 0;
    set.m_AlphaPos[1] = 200;
    set.m_AlphaPos[2] = 255;
    makeClut(&set, FilClutMade, 0, 0x80808080);
    endGif();
    loadClut(0x1C04, FilClutMade);
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(FILTER_ADDR / 32, DISPLAY_W / 128, 0, 0));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W / 2 - 1, 0, FILTER_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(1, 2, 0, 2, 0));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W / 2 - 1, 0, DISPLAY_H / 2 - 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE, DISPLAY_W / 128, 0x1B, 8, FILTER_TH, 1, 1, 0x1C04, 0, 0, 0, 1));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 128; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, FILTER_H - 1));
        addSt(SCE_GS_ST, 0.0f, 0.0f);
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addSt(SCE_GS_ST, 1.0f, DISPLAY_HF / DISPLAY_TEX_HF);
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ(0x800 * 16, (DISPLAY_TOP + DISPLAY_H / 2) * 16, 0xFFFF));
    }
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 1, DISPLAY_W / 2 - 1, 1, DISPLAY_H / 2 - 1));
    m_IsLarge ^= 1;
    u32 alpha;
    SPREAD_SMALL(0, 2, 0x40, 0, 4.0f);
    SPREAD_SMALL(2, 1, 0x80, 0, 8.0f);
    SPREAD_SMALL(1, 2, 0xC0, 0, 12.0f);
    SPREAD_SMALL(2, 1, 0x100, 0, 16.0f);
    SPREAD_SMALL(1, 2, 0x140, 0, 20.0f);
    copySmall(2, 3);
    SPREAD_SMALL(0, 2, 0, 0x40, 4.0f);
    SPREAD_SMALL(2, 1, 0, 0x80, 8.0f);
    SPREAD_SMALL(1, 2, 0, 0xC0, 12.0f);
    SPREAD_SMALL(2, 1, 0, 0x100, 16.0f);
    SPREAD_SMALL(1, 2, 0, 0x140, 20.0f);
    addSmall(2, 3, 0, 0, 0x80);
    SPREAD_SMALL(0, 2, -0x40, 0, 4.0f);
    SPREAD_SMALL(2, 1, -0x80, 0, 8.0f);
    SPREAD_SMALL(1, 2, -0xC0, 0, 12.0f);
    SPREAD_SMALL(2, 1, -0x100, 0, 16.0f);
    SPREAD_SMALL(1, 2, -0x140, 0, 20.0f);
    addSmall(2, 3, 0, 0, 0x80);
    SPREAD_SMALL(0, 2, 0, -0x40, 4.0f);
    SPREAD_SMALL(2, 1, 0, -0x80, 8.0f);
    SPREAD_SMALL(1, 2, 0, -0xC0, 12.0f);
    SPREAD_SMALL(2, 1, 0, -0x100, 16.0f);
    SPREAD_SMALL(1, 2, 0, -0x140, 20.0f);
    addSmall(2, 3, 0, 0, 0x80);
    addReg(SCE_GS_PRIM, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE | SCE_GS_PRIM_FST | SCE_GS_PRIM_CTXT2);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, 0, 0xFF000000));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_ALPHA_2, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80));
    addReg(SCE_GS_CLAMP_2, SCE_GS_SET_CLAMP(2, 2, 0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_TEX0_2, SCE_GS_SET_TEX0(FILTER_ADDR + FILTER_SIZE * 3, DISPLAY_W / 128, 0, 8, 8, 0, 1, 0, 0, 1, 0, 2));
    addReg(SCE_GS_TEX1_2, SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0));
    for (int i = 0; i < DISPLAY_W / 64; i++) {
        addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(i * 64, i * 64 + 63, 0, DISPLAY_H - 1));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(m_IsLarge * 16), (u32)(m_IsLarge * 16)));
        addReg(SCE_GS_XYZ3, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2) * 16, DISPLAY_TOP * 16, 0xFFFF));
        addReg(SCE_GS_UV, SCE_GS_SET_UV((u32)(DISPLAY_W / 2 * 16 + m_IsLarge * 18), (u32)(DISPLAY_H / 2 * 16 + m_IsLarge * 18)));
        addReg(SCE_GS_XYZ2, SCE_GS_SET_XYZ((0x800 - DISPLAY_W / 2 + DISPLAY_W) * 16, (DISPLAY_TOP + DISPLAY_H) * 16, 0xFFFF));
    }
    m_IsLarge ^= 1;
}
