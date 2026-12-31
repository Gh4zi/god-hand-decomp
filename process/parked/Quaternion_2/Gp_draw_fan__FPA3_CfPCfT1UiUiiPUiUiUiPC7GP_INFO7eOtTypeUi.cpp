/* 97.83% with -mvu0-use-vf0-vf15, 322 of 322: only $v0 and $v1 exchanged at 7 places (w needs $v1, the address of DISPLAY_TOP $v0; ours the other way round).
   In the second run of the loop pass the loop must have 74 to 76 instructions (T is 79, 76, 73): then the addresses of DISPLAY_W and DISPLAY_TOP leave it and 0x800 stays. Two locals of the point in all
   (x in both arms, or x and y in one) give 74, with DISPLAY_TOP read in a local in front of 0x800. GUESS: that x is a local; an inline function for the three numbers gives 91.61% (x, y, z) or 95.96% (the point).
   With DisplayW() in place of DISPLAY_W it matches only without the option (T 64): that form was fitted, do not use it.
   Tried for the exchange, no change: w halved in place or in a second local, the left edge in a local, top * 16 in the local, top in front of w, point.x in a local.
   Excluded: pPoint[i] in both arms, s and t through a pointer or two locals, pCamWork itself, x as a variable that is set twice (0x800 stays, but then 5 leaves).
   Next: x.i.lreg / x.i.greg of this form: the length of w against that of its sign (srl 31); the two addresses are made again by reload inside the loop, that takes the register. */
GP_FAN_WORK *Gp_draw_fan(const f32 (*pos)[4], const f32 *s, const f32 *t, u32 num, u32 color, int isScreen, u32 *pTex, u32 texAddr, u32 clutAddr,
                         const GP_INFO *info, eOtType otType, u32 otNo) {
    if (num < 3) {
        return NULL;
    }
    u32 size = num * sizeof(GP_TEX_POINT);
    GP_FAN_PACKET *pPacket = (GP_FAN_PACKET *)Gp_alloc(size + sizeof(GP_FAN_PACKET) + sizeof(PACKET_TAG));
    if (pPacket == NULL) {
        return NULL;
    }
    cMatrix mtx;
    cIVec point;
    GP_TEX_POINT *pPoint = (GP_TEX_POINT *)(pPacket + 1);
    PACKET_TAG *pEnd = (PACKET_TAG *)((u8 *)pPoint + size);
    sceGsTex0 tex0;
    switch (getTexFileKind(pTex)) {
    case TEX_FILE_TIM2:
        setTexTim2(pPacket, pTex, texAddr, clutAddr, &tex0);
        break;
    case TEX_FILE_TIM2_32:
        setTexTim2Fast(pPacket, pTex, texAddr, clutAddr, &tex0);
        break;
    case TEX_FILE_PACK:
        setTexPack(pPacket, pTex, texAddr, clutAddr, &tex0);
        tex0.TBP0 += texAddr;
        tex0.CBP = clutAddr;
        tex0.TCC = 1;
        break;
    case TEX_FILE_SET:
        return NULL;
    }
    pPacket->head.dma = DMA_TAG_CNT | (size / 16 + 9);
    pPacket->head.vif[0] = VIF1_FLUSH;
    pPacket->head.vif[1] = VIF1_DIRECT | (size / 16 + 9);
    pPacket->head.gif = SCE_GIF_SET_TAG(6, 0, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->head.gifRegs = SCE_GIF_PACKED_AD;
    pPacket->texFlush.set(0xFF, SCE_GS_TEXFLUSH);
    pPacket->alpha.set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
    pPacket->test.set(SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    pPacket->clamp.set(SCE_GS_SET_CLAMP(0, 0, 0, 0, 0, 0), SCE_GS_CLAMP_1);
    pPacket->tex0.set(*(u64 *)&tex0, SCE_GS_TEX0_1);
    pPacket->tex1.set(SCE_GS_SET_TEX1(0, 0, 1, 1, 0, 0, 0), SCE_GS_TEX1_1);
    pPacket->setGif(SCE_GIF_SET_TAG(size / 16 + 1, 1, 1, SCE_GS_PRIM_TRIFAN | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    f32 q = 1.0f;
    pPacket->rgbaq.data = SCE_GS_SET_RGBAQ(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, (color >> 24) & 0xFF, *(u32 *)&q);
    pPacket->rgbaq.addr = SCE_GS_RGBAQ;
    int no = ((0x400 - (point.z >> 8)) & 0xFFF) + 50;
    if (no >= 0x400) {
        no = 0x3FF;
    }
    for (u32 i = 0; i < num; i++) {
        if (!isScreen) {
            sceVu0CopyMatrix(mtx.m, CamWork()->m_ScreenMtx.m);
            sceVu0RotTransPers(point, mtx.m, pos[i], 0);
        } else {
            sceVu0FTOI4Vector(point, pos[i]);
            int w = DISPLAY_W;
            int top = DISPLAY_TOP;
            point.x += (0x800 - w / 2) * 16;
            point.y += top * 16;
        }
        if (i != 0) {
            int x = point.x;
            pPoint[i].xyz.data = SCE_GS_SET_XYZ(x, point.y, point.z >> 4);
            pPoint[i].xyz.addr = SCE_GS_XYZ2;
        } else {
            int x = point.x;
            pPoint[0].xyz.data = SCE_GS_SET_XYZ(x, point.y, point.z >> 4);
            pPoint[0].xyz.addr = SCE_GS_XYZ3;
        }
        pPoint[i].st.s = s[i];
        pPoint[i].st.t = t[i];
        pPoint[i].st.addr = SCE_GS_ST;
    }
    pEnd->dma = DMA_TAG_END;
    pEnd->vif[0] = VIF1_FLUSH;
    pEnd->vif[1] = VIF1_NOP;
    if (info != NULL) {
        if (info->m_Flag & GP_INFO::TEST) {
            pPacket->test.data = info->m_Test;
        }
        if (info->m_Flag & GP_INFO::CLAMP) {
            pPacket->clamp.data = info->m_Clamp;
            pPacket->clamp.addr = SCE_GS_CLAMP_1;
        }
    }
    if (!isScreen) {
        if (no > 0) {
            if (otType == OT_TYPE_2) {
                OtManager.add(otType, no, pPacket, pEnd);
            } else {
                OtManager.add(otType, otNo, pPacket, pEnd);
            }
        }
    } else {
        OtManager.add(otType, otNo, pPacket, pEnd);
    }
    return (GP_FAN_WORK *)pPacket;
}
