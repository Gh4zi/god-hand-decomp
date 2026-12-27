/* 94.22%, 173 of 173 instructions. It returns the packet.
   Every instruction is there; only the order in front of the loop differs: `color >> 24` (moved up from the statement of rgbaq by the first scheduling) stands too early.
   Excluded: place and form of p, q, the colour (own variables, getRgbaq), the order of the first registers, `&pPacket->end` in a variable, the loop in both arms of a test (it is then not joined).
   Next: what else stood in front of the loop and is gone (as `no`, which nobody reads in the two others), or two equal arms that are joined late, as in cPlCamera::lookSubjective. permute.py was started once and ended without a result. */
void *Gp_draw_sprite(const f32 (*pos)[4], u32 color, u32 num, const GP_INFO *info, eOtType otType, u32 otNo) {
    GP_SPRITE_PACKET *pPacket = (GP_SPRITE_PACKET *)Gp_alloc(sizeof(GP_SPRITE_PACKET));
    if (pPacket == NULL) {
        return NULL;
    }
    cIVec point[2];
    pPacket->head.dma = DMA_TAG_CNT | 8;
    pPacket->head.vif[0] = VIF1_FLUSH;
    pPacket->head.vif[1] = VIF1_DIRECT | 8;
    pPacket->head.gif = SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->head.gifRegs = SCE_GIF_PACKED_AD;
    pPacket->test.set(SCE_GS_SET_TEST(1, 5, 0x80, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    const f32 (*p)[4];
    p = &pos[1];
    for (int i = 2; i != 0; i--) {
        sceVu0FTOI4Vector(point[i - 1], *p);
        p--;
        point[i - 1].x += (0x800 - DISPLAY_W / 2) * 16;
        point[i - 1].y += DISPLAY_TOP * 16;
    }
    pPacket->setGif(SCE_GIF_SET_TAG(5, 1, 1, SCE_GS_PRIM_SPRITE | SCE_GS_PRIM_TME, SCE_GIF_PACKED, 1));
    f32 q = 1.0f;
    pPacket->rgbaq.data = SCE_GS_SET_RGBAQ(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, (color >> 24) & 0xFF, *(u32 *)&q);
    pPacket->rgbaq.addr = SCE_GS_RGBAQ;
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
        if (info->m_Flag & GP_INFO::TEST) {
            pPacket->test.data = info->m_Test;
        }
        if (info->m_Flag & GP_INFO::UV_RECT) {
            pPacket->point[0].st.s = info->m_Uv[0];
            pPacket->point[0].st.t = info->m_Uv[1];
            pPacket->point[1].st.s = info->m_Uv[2];
            pPacket->point[1].st.t = info->m_Uv[3];
        }
    }
    OtManager.add(otType, otNo, pPacket, &pPacket->end);
    return pPacket;
}
