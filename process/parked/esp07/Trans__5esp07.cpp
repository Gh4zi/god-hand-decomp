/* 84.7%, 660 of 659 instructions (42% before). Includes: cObj, display, fpu, gp, texture. s_CenterQ (0x61b640) stands in front of s_IsReady (0x61b644) in .bss.
   Open: 1.0f lies in two registers in the game: $f25, taken out of the loop, for pos[][3] and s_CenterQ, and $f23, made anew behind the loop over j, for g_EspCornerQ and `rate`. Ours has only one,
   so pos[][3] loads its own 1.0f into $f0 inside of the loop; nearly all other differences of registers and places on the stack follow from it.
   Excluded: rate in front of, between and behind g_EspCornerQ and the center; g_EspCornerQ, the corners and the center as inline functions (80.1, 58.4%); no variable for rate (74.4%).
   Next: a second place that changes `rate` (then loop.c does not take it for a constant); the first `if` of the loop. Not the cause: u8 for r, g, b, a.
   Found: the loop over j counts down; m_Zoom in a variable in front of the loop; gsToPixel(); the packet as in esp18::Trans; TEX0 with plain numbers. */
static f32 s_CenterQ; /* 1 / w of the center */
/* the corners in the order of a fan */
static int s_FanOrder[5] = {0, 1, 3, 2, 0};

void esp07::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (!s_IsReady) {
        return;
    }
    f32 zoom = m_Zoom;
    for (int i = m_Num - 1; i >= 0; i--) {
        u64 *pReg = (u64 *)Gp_alloc(0x1D0);
        if (!pReg) {
            return;
        }
        sceVu0IVECTOR corner[4];
        {
            sceVu0FVECTOR pos[4];
            f32 x0 = 0.0f;
            f32 y0 = 0.0f;
            f32 x1 = DISPLAY_WF;
            f32 y1 = DISPLAY_HF;
            pos[2][0] = x0;
            pos[0][0] = x0;
            pos[3][0] = x1;
            pos[1][1] = y0;
            pos[0][1] = y0;
            pos[1][0] = x1;
            pos[3][1] = y1;
            pos[2][1] = y1;
            pos[0][2] = pos[1][2] = pos[2][2] = pos[3][2] = 0.0f;
            pos[0][3] = pos[1][3] = pos[2][3] = pos[3][3] = 1.0f;
            for (int j = 3; j >= 0; j--) {
                corner[j][0] = (int)(pos[j][0] * 16.0f) + ((0x800 - DISPLAY_W / 2) << 4);
                corner[j][1] = (int)(pos[j][1] * 16.0f) + (DISPLAY_TOP << 4);
                corner[j][2] = 0xFFF00;
                corner[j][3] = 1;
            }
        }
        f32 rate = 1.0f;
        g_EspCornerQ[0] = 1.0f;
        g_EspCornerQ[1] = 1.0f;
        g_EspCornerQ[2] = 1.0f;
        g_EspCornerQ[3] = 1.0f;
        sceVu0IVECTOR center;
        center[0] = (int)(m_CenterX * 16.0f) + ((0x800 - DISPLAY_W / 2) << 4);
        center[1] = (int)(m_CenterY * 16.0f) + (DISPLAY_TOP << 4);
        center[2] = 0xFFF00;
        center[3] = 1;
        s_CenterQ = 1.0f;
        f32 s[5];
        f32 t[5];
        f32 rateY = DISPLAY_HF / (f32)DISPLAY_TEX_H;
        s[0] = zoom + (f32)(gsToPixel(corner[0][0]) + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[0] = zoom + (f32)(gsToPixel(corner[0][1]) + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
        s[1] = -zoom + (f32)(gsToPixel(corner[1][0]) + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[1] = zoom + (f32)(gsToPixel(corner[1][1]) + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
        s[2] = zoom + (f32)(gsToPixel(corner[2][0]) + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[2] = -zoom + (f32)(gsToPixel(corner[2][1]) + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
        s[3] = -zoom + (f32)(gsToPixel(corner[3][0]) + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[3] = -zoom + (f32)(gsToPixel(corner[3][1]) + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
        s[4] = (f32)(gsToPixel(center[0]) + DISPLAY_W / 2) / DISPLAY_WF + 1.0f / 512.0f;
        t[4] = (f32)(gsToPixel(center[1]) + DISPLAY_H / 2) * (rateY / DISPLAY_HF) + 1.0f / 512.0f;
        if (Sys.isType578() && i == 0) {
            f32 rateX = (f32)DISPLAY_TEX_W / 512.0f;
            s[0] = zoom + (f32)(gsToPixel(corner[0][0]) + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[0] = zoom + (f32)(gsToPixel(corner[0][1]) + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
            s[1] = -zoom + (f32)(gsToPixel(corner[1][0]) + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[1] = zoom + (f32)(gsToPixel(corner[1][1]) + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
            s[2] = zoom + (f32)(gsToPixel(corner[2][0]) + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[2] = -zoom + (f32)(gsToPixel(corner[2][1]) + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
            s[3] = -zoom + (f32)(gsToPixel(corner[3][0]) + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[3] = -zoom + (f32)(gsToPixel(corner[3][1]) + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
            s[4] = (f32)(gsToPixel(center[0]) + DISPLAY_W / 2) / DISPLAY_WF * rateX + 1.0f / 512.0f;
            t[4] = (f32)(gsToPixel(center[1]) + DISPLAY_H / 2) / DISPLAY_HF + 1.0f / 512.0f;
        }
        ESP_COLOR color = m_Color * 128.0f;
        color.clamp(0.0f, 255.0f);
        color.a *= rate;
        color.a *= getNearRate();
        int r = (u8)(int)color.r;
        int g = (u8)(int)color.g;
        int b = (u8)(int)color.b;
        int a = (u8)(int)color.a;
        PACKET_HEAD *pPacket = (PACKET_HEAD *)pReg;
        pPacket->dma = DMA_TAG_CNT | 0x1C;
        pPacket->vif[1] = VIF1_DIRECT | 0x1C;
        pPacket->vif[0] = VIF1_NOP;
        g_pEspGifTag = 0;
        pReg = &pPacket->gif;
        putGifTag(pReg, SCE_GIF_SET_TAG(27, 1, 1, SCE_GS_PRIM_TRIFAN | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
        putGsReg(pReg, SCE_GS_CLAMP_1, 0);
        putGsReg(pReg, SCE_GS_TEST_1, SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, 2));
        bool isMasked = isFlagClear(m_Flag, 0x80000);
        putGsReg(pReg, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(0xF8, SCE_GS_PSMZ16S, isMasked));
        putGsReg(pReg, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0xFF000000));
        putGsReg(pReg, SCE_GS_TEXA, SCE_GS_SET_TEXA(0x80, 0, 0));
        setAlphaReg((PACKET_REG *)pReg);
        pReg += 2;
        if (i == 0) {
            putGsReg(pReg, SCE_GS_TEX0_1, SCE_GS_SET_TEX0(0, DISPLAY_TEX_W / 64, SCE_GS_PSMCT24, 9, 9, 1, 0, 0, 0, 0, 0, 1));
        } else {
            putGsReg(pReg, SCE_GS_TEX0_1, SCE_GS_SET_TEX0(0x3C00, 4, SCE_GS_PSMCT24, 8, 8, 1, 0, 0, 0, 0, 0, 1));
        }
        putPacketSt(pReg, s[4] * s_CenterQ, t[4] * s_CenterQ);
        putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&s_CenterQ));
        putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(center[0], center[1], center[2] >> 4));
        for (u32 j = 0; j < 5; j++) {
            int no = s_FanOrder[j];
            putPacketSt(pReg, s[no] * g_EspCornerQ[no], t[no] * g_EspCornerQ[no]);
            putGsReg(pReg, SCE_GS_RGBAQ, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&g_EspCornerQ[no]));
            putGsReg(pReg, SCE_GS_XYZ2, SCE_GS_SET_XYZ(corner[no][0], corner[no][1], corner[no][2] >> 4));
        }
        putGsReg(pReg, SCE_GS_ZBUF_1, SCE_GS_SET_ZBUF(0xF8, SCE_GS_PSMZ16S, 0));
        putGsReg(pReg, SCE_GS_FRAME_1, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0));
        addOt(1, pPacket, 0, 1, 1);
    }
}
