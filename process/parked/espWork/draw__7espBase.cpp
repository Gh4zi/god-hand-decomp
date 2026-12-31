/* 93.94%, 709 instructions for 708. The text is that of esp01::draw with one colour.
   Open: the product with getAlpha(): the game has no `nop; nop` in front of its first division and loads color.a behind it, m_pObj in $a0 for $a1; the colour: r in $fp, b in $s6, a in $s7, ours r in $s6,
   b in $s7, a in $fp; the end: the registers of the last FRAME (like esp01::draw).
   Excluded: u8, u32 and u64 for r, g, b, a and their order; getAlpha() written out; ?: ; the arms turned round. Next: getAlpha() that tests MODEL_NO_CLIP_OUT itself. */
/* Needs in espWork.cpp: cCamera.h, display.h, fpu.h, gp.h, mtx.h, texture.h, the texts below. */
/* set in front of each use */

extern sceVu0FVECTOR s_Center;
extern sceVu0FVECTOR s_Origin;
extern sceVu0FVECTOR s_Place[4];
extern sceVu0IVECTOR s_Corner[4]; /* the place of each corner on the screen */

void espBase::draw() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_Color.a < 0.001f) {
        return;
    }
    int z;
    {
        int isScaled = 0;
        cVec scale;
        if (isControlled() == 1 && m_pControl->m_Flag & 1) {
            isScaled = 1;
            scale = getLocalScale();
            cVec next = scale;
            next *= m_pControl->m_Scale;
            setLocalScale(next);
        }
        if (!(m_Flag & FLAG_DEPTH)) {
            z = calcCornerFlat(s_Corner);
        } else {
            z = calcCorner(s_Corner);
        }
        if (isScaled == 1) {
            setLocalScale(scale);
        }
    }
    if (z < 0) {
        return;
    }
    f32 rate = 1.0f;
    int end = (m_NearFade + m_FadeWidth) * 2;
    int start;
    if (m_NearFade) {
        start = m_NearFade * 2;
        if (z < start) {
            return;
        }
        if (z < end) {
            rate = (f32)(z - start) / (f32)(m_FadeWidth * 2);
        }
    }
    start = (m_FarFade - m_FadeWidth) * 2;
    if (m_FarFade) {
        end = m_FarFade * 2;
        if (z > end) {
            return;
        }
        if (z > start) {
            rate = fpuAbs(z - end) / (m_FadeWidth * 2);
        }
    }
    if (m_VanishFrame) {
        rate *= (f32)(m_VanishFrame - m_VanishCnt) / (f32)m_VanishFrame;
    }
    if (isControlled() == 1 && (m_pControl->m_Flag >> 1) & 1) {
        rate *= m_pControl->m_Alpha;
    }
    int type = 1;
    if (field_0x101 >= 3) {
        type = 2;
    }
    int texNo = cVram_work.load(m_pTim2, type);
    int texW;
    int texH;
    getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1].m_Data, &texW, &texH);
    f32 du = (f32)(texW / m_PatCols) / (f32)texW;
    f32 dv = (f32)(texH / m_PatRows) / (f32)texH;
    f32 u = (f32)(m_PatPicNo % m_PatCols) * du;
    f32 v = (f32)(m_PatPicNo / m_PatCols) * dv;
    if (m_Flag & FLAG_FLIP_S) {
        u += du;
        du = -du;
    }
    if (m_Flag & FLAG_FLIP_T) {
        v += dv;
        dv = -dv;
    }
    ESP_COLOR color = m_Color * 128.0f;
    color.clamp(0.0f, 255.0f);
    if (m_pObj && !isFlag(FLAG_OWN_ALPHA)) {
        if (m_pObj->m_ModelFlag & cModel::MODEL_NO_CLIP_OUT) {
            color.a = 0.0f;
        } else {
            color.a *= m_pObj->getAlpha();
        }
    } else {
        color.a *= rate;
    }
    int r = (u8)color.r;
    int g = (u8)color.g;
    int b = (u8)color.b;
    int a = (u8)color.a;
    PACKET_HEAD *pPacket = (PACKET_HEAD *)Gp_alloc(0x180);
    if (!pPacket) {
        return;
    }
    pPacket->dma = DMA_TAG_CNT | 0x17;
    pPacket->vif[1] = VIF1_DIRECT | 0x17;
    pPacket->vif[0] = VIF1_NOP;
    g_pEspGifTag = 0;
    u64 *pReg = &pPacket->gif;
    putGifTag(pReg, SCE_GIF_SET_TAG(6, 0, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_1000) {
        putPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0), SCE_GS_FRAME_1);
    } else {
        putPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0xFF000000), SCE_GS_FRAME_1);
    }
    putPacketReg(pReg, 0, SCE_GS_CLAMP_1);
    if (m_Flag & 0x1000 || field_0x101 == 4) {
        putPacketReg(pReg, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    } else {
        putPacketReg(pReg, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    }
    bool isMasked = isFlagClear(m_Flag, 0x80000);
    putPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, SCE_GS_PSMZ16S, isMasked), SCE_GS_ZBUF_1);
    setAlphaReg((PACKET_REG *)pReg);
    pReg += 2;
    putPacketReg(pReg, cVram_work.getTex0(texNo), SCE_GS_TEX0_1);
    closeGifTag();
    putGifTag(pReg, SCE_GIF_SET_TAG(12, 1, 0, 0, SCE_GIF_PACKED, 1));
    putPacketSt(pReg, u * g_EspCornerQ[0], v * g_EspCornerQ[0]);
    putPacketReg(pReg, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&g_EspCornerQ[0]), SCE_GS_RGBAQ);
    putPacketReg(pReg, SCE_GS_SET_XYZ(s_Corner[0][0], s_Corner[0][1], s_Corner[0][2] >> 4), SCE_GS_XYZ2);
    putPacketSt(pReg, (u + du) * g_EspCornerQ[1], v * g_EspCornerQ[1]);
    putPacketReg(pReg, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&g_EspCornerQ[1]), SCE_GS_RGBAQ);
    putPacketReg(pReg, SCE_GS_SET_XYZ(s_Corner[1][0], s_Corner[1][1], s_Corner[1][2] >> 4), SCE_GS_XYZ2);
    putPacketSt(pReg, u * g_EspCornerQ[2], (v + dv) * g_EspCornerQ[2]);
    putPacketReg(pReg, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&g_EspCornerQ[2]), SCE_GS_RGBAQ);
    putPacketReg(pReg, SCE_GS_SET_XYZ(s_Corner[2][0], s_Corner[2][1], s_Corner[2][2] >> 4), SCE_GS_XYZ2);
    putPacketSt(pReg, (u + du) * g_EspCornerQ[3], (v + dv) * g_EspCornerQ[3]);
    putPacketReg(pReg, SCE_GS_SET_RGBAQ(r, g, b, a, *(u32 *)&g_EspCornerQ[3]), SCE_GS_RGBAQ);
    putPacketReg(pReg, SCE_GS_SET_XYZ(s_Corner[3][0], s_Corner[3][1], s_Corner[3][2] >> 4), SCE_GS_XYZ2);
    closeGifTag();
    putGifTag(pReg, SCE_GIF_SET_TAG(2, 1, 0, 0, SCE_GIF_PACKED, 1));
    putPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, SCE_GS_PSMZ16S, 0), SCE_GS_ZBUF_1);
    putPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0), SCE_GS_FRAME_1);
    addOt(z, pPacket, 0);
}
