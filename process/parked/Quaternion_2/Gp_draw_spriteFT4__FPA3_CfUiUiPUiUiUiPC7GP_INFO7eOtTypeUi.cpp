/* 94.89%, 352 of 352 instructions.
   Every instruction is there; only the order in front of the loop differs: `color >> 24` (moved up from the statement of rgbaq by the first scheduling) stands two places too early.
   Excluded: place and form of p, q, the colour (own variables, getRgbaq), the order of the first registers, `&pPacket->end` in a variable, the loop in both arms of a test (it is then not joined).
   Next: what else stood in front of the loop and is gone (as `no`, which nobody reads in the two others), or two equal arms that are joined late, as in cPlCamera::lookSubjective. permute.py was started once and ended without a result. */
GP_FT4_WORK *Gp_draw_spriteFT4(const f32 (*pos)[4], u32 color, u32 num, u32 *pTex, u32 texAddr, u32 clutAddr, const GP_INFO *info, eOtType otType, u32 otNo) {
    GP_SPRITE_TEX_PACKET *pPacket = (GP_SPRITE_TEX_PACKET *)Gp_alloc(sizeof(GP_SPRITE_TEX_PACKET));
    if (pPacket == NULL) {
        return NULL;
    }
    cIVec point[2];
    sceGsTex0 tex0;
    switch (getTexFileKind(pTex)) {
    case TEX_FILE_TIM2:
        setTexTim2(pPacket, pTex, texAddr, clutAddr, &tex0);
        break;
    case TEX_FILE_TIM2_FAST:
        setTexTim2Fast(pPacket, pTex, texAddr, clutAddr, &tex0);
        break;
    case TEX_FILE_PACK:
        setTexPack(pPacket, pTex, texAddr, clutAddr, &tex0);
        tex0.TBP0 += texAddr;
        tex0.CBP = clutAddr;
        tex0.TCC = 1;
        break;
    case TEX_FILE_NONE:
        return NULL;
    }
    pPacket->head.dma = DMA_TAG_CNT | (13);
    pPacket->head.vif[0] = VIF1_FLUSH;
    pPacket->head.vif[1] = VIF1_DIRECT | (13);
    pPacket->head.gif = SCE_GIF_SET_TAG(6, 0, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->head.gifRegs = SCE_GIF_PACKED_AD;
    pPacket->texFlush.set(0xFF, SCE_GS_TEXFLUSH);
    pPacket->alpha.set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
    pPacket->test.set(SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    pPacket->clamp.set(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), SCE_GS_CLAMP_1);
    pPacket->tex0.set(*(u64 *)&tex0, SCE_GS_TEX0_1);
    pPacket->tex1.set(SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    const f32 (*p)[4];
    p = &pos[1];
    for (int i = 2; i != 0; i--) {
        sceVu0FTOI4Vector(point[i - 1], *p);
        p--;
        point[i - 1].x += (0x800 - DISPLAY_W / 2) * 16;
        point[i - 1].y += DISPLAY_TOP * 16;
    }
    pPacket->setGif(SCE_GIF_SET_TAG(5, 1, 1, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    f32 q = 1.0f;
    pPacket->rgbaq.data = SCE_GS_SET_RGBAQ(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, (color >> 24) & 0xFF, *(u32 *)&q);
    pPacket->rgbaq.addr = SCE_GS_RGBAQ;
    int no = ((0x400 - (point[0].z >> 8)) & 0xFFF) + 50;
    if (no >= 0x400) {
        no = 0x3FF;
    }
    pPacket->point[0].xyz.data = SCE_GS_SET_XYZ(point[0].x, point[0].y, point[0].z >> 4);
    pPacket->point[0].xyz.addr = SCE_GS_XYZ3;
    pPacket->point[1].xyz.data = SCE_GS_SET_XYZ(point[1].x, point[1].y, point[1].z >> 4);
    pPacket->point[1].xyz.addr = SCE_GS_XYZ2;
    pPacket->point[0].st.s = 0.0f;
    pPacket->point[0].st.t = 0.0f;
    pPacket->point[0].st.addr = SCE_GS_ST;
    pPacket->point[1].st.s = 1.0f;
    pPacket->point[1].st.t = 1.0f;
    pPacket->point[1].st.addr = SCE_GS_ST;
    pPacket->end.dma = DMA_TAG_END;
    pPacket->end.vif[0] = VIF1_FLUSH;
    pPacket->end.vif[1] = VIF1_NOP;
    if (info != NULL) {
        if (info->m_Flag & GP_INFO::UV_RECT) {
            pPacket->point[0].st.s = info->m_Uv[0];
            pPacket->point[0].st.t = info->m_Uv[1];
            pPacket->point[1].st.s = info->m_Uv[2];
            pPacket->point[1].st.t = info->m_Uv[3];
        }
        if (info->m_Flag & GP_INFO::CUT_END) {
            int x = point[0].x + (int)((point[1].x - point[0].x) * info->m_RateX);
            int y = point[0].y + (int)((point[1].y - point[0].y) * info->m_RateY);
            pPacket->point[1].xyz.data = SCE_GS_SET_XYZ(x, y, point[1].z >> 4);
            f32 u = pPacket->point[0].st.s + (pPacket->point[1].st.s - pPacket->point[0].st.s) * info->m_RateX;
            f32 v = pPacket->point[0].st.t + (pPacket->point[1].st.t - pPacket->point[0].st.t) * info->m_RateY;
            pPacket->point[1].st.s = u;
            pPacket->point[1].st.t = v;
        }
        if (info->m_Flag & GP_INFO::CUT_START) {
            int x = point[1].x + (int)((point[0].x - point[1].x) * info->m_RateX);
            int y = point[1].y + (int)((point[0].y - point[1].y) * info->m_RateY);
            pPacket->point[0].xyz.data = SCE_GS_SET_XYZ(x, y, point[0].z >> 4);
        }
        if (info->m_Flag & GP_INFO::TEST) {
            pPacket->test.data = info->m_Test;
        }
    }
    if (num) {
        OtManager.add(otType, otNo, pPacket, &pPacket->end);
    } else {
        OtManager.add(otType, otNo, pPacket, &pPacket->end);
    }
    return (GP_FT4_WORK *)pPacket;
}
