/* 99.24%, 793 of 792 instructions. Includes: cObj, fpu, gp, packet, texture. Everything is right but the last block, the closing GIF tag:
   the game has `li $v1, 0xE` as its first instruction (reorg puts it into the slot of the `beqz` of closeGifTag) and the ZBUF number in $v1, so its `lui` comes behind `sw $v1, 0x8`;
   ours has the tag first, 0xE second, and the ZBUF number in $a1. The end of esp01::draw is the same kind of miss.
   Found: edge is a u8, the prim is put together from (u64)isShaded << 3, the tag is an argument that is worked out before closeGifTag.
   Excluded: 0xE as a variable (alone, shared with the other tags, u64), order of the stores, order of the two halves of the ZBUF register, addOt as int, permute.py (5 minutes). */
inline void openTag(u64 *&p, u64 tag) {
    closeGifTag();
    p[0] = tag;
    ((u32 *)p)[2] = SCE_GIF_PACKED_AD;
    ((u32 *)p)[3] = 0;
    p += 2;
}
void esp08::draw() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_pObj && m_pObj->m_ModelFlag & cModel::MODEL_NO_CLIP_OUT && !isFlag(FLAG_OWN_ALPHA)) {
        return;
    }
    if (m_Flag & 0x200) {
        return;
    }
    int z = 0;
    if (m_Flag & FLAG_DEPTH) {
        cMatrix mtx;
        MtxCopy(mtx, CamWork()->m_ProjMtx);
        if (checkFlag(FLAG_CAMERA_ROT) && checkFlag(FLAG_KEEP_ROT) && checkFlag(FLAG_FACE_CAMERA)) {
            cMatrix local;
            cMatrix view;
            MtxCopy(view, CamWork()->m_ViewMtx);
            cVec pos = getWorldTranslation();
            pos *= view;
            MtxCopy(local, getLocalMatrix());
            MtxSetTrans(local, pos);
            MtxMultiply(mtx, mtx, local);
        } else if (m_Flag & FLAG_KEEP_ROT) {
            cMatrix local;
            cMatrix world;
            cMatrix view;
            MtxCopy(view, CamWork()->m_ViewMtx);
            cVec pos = getWorldTranslation();
            pos *= view;
            MtxCopy(world, getLocalMatrix());
            cVec rot = CamWork()->m_Rot;
            rot.y = 0.0f;
            MtxMulRotVec(local, world, rot, 4);
            MtxSetTrans(local, pos);
            MtxMultiply(mtx, mtx, local);
        } else {
            cMatrix world;
            cMatrix screen;
            MtxCopy(world, getWorldMatrix());
            MtxCopy(screen, CamWork()->m_ScreenMtx);
            MtxMultiply(mtx, screen, world);
        }
        f32 offset = 0.0f;
        int isOut;
        if (m_DepthOffset != 0.0f) {
            cVec pos = getWorldTranslation();
            isOut = calcDepthOffset(mtx, pos, m_DepthOffset, &z, &offset);
        } else {
            isOut = calcDepth(mtx, &z);
        }
        if (isOut) {
            return;
        }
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
        color.a *= m_pObj->getAlpha();
    } else {
        color.a *= rate;
    }
    u32 r = (u8)(int)color.r;
    u32 g = (u8)(int)color.g;
    u32 b = (u8)(int)color.b;
    u8 a = (u8)(int)color.a;
    u32 pointNum = m_Num * (m_Num - 1) * 2;
    u32 num = pointNum * 3;
    u8 edge;
    PACKET_HEAD *pPacket = (PACKET_HEAD *)Gp_alloc((num + 10) * 16);
    if (!pPacket) {
        return;
    }
    pPacket->dma = DMA_TAG_CNT | (num + 9);
    pPacket->vif[1] = VIF1_DIRECT | (num + 9);
    pPacket->vif[0] = VIF1_NOP;
    u64 *pReg = &pPacket->gif;
    edge = 0;
    int isShaded;
    if (m_EdgeType != EDGE_TYPE_NONE) {
        isShaded = 1;
        if (m_EdgeType == EDGE_TYPE_FULL) {
            edge = a;
        } else if (m_EdgeType == EDGE_TYPE_HALF) {
            edge = a / 2;
        } else if (m_EdgeType == EDGE_TYPE_QUARTER) {
            edge = a / 4;
        }
    } else {
        isShaded = 0;
    }
    g_pEspGifTag = 0;
    putGifTag(pReg, SCE_GIF_SET_TAG(5, 0, 1, (u64)isShaded << 3 | SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    putPacketReg(pReg, 0, SCE_GS_CLAMP_1);
    if (m_Flag & 0x1000) {
        putPacketReg(pReg, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    } else {
        putPacketReg(pReg, SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    }
    bool isMasked = isFlagClear(m_Flag, 0x80000);
    putPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, SCE_GS_PSMZ16S, isMasked), SCE_GS_ZBUF_1);
    setAlphaReg((PACKET_REG *)pReg);
    pReg += 2;
    putPacketReg(pReg, cVram_work.getTex0(texNo), SCE_GS_TEX0_1);
    u64 loop = num;
    openTag(pReg, SCE_GIF_SET_TAG(loop, 1, 0, 0, SCE_GIF_PACKED, 1));
    u32 alpha = a;
    for (u32 i = 0; i < m_Num - 1; i++) {
        u32 clip = 2; /* a bit for each of the last points that lies outside */
        for (u32 j = 0; j < m_Num; j++) {
            for (u32 k = i; k < i + 2; k++) {
                if (m_EdgeType != EDGE_TYPE_NONE) {
                    if (j == 0 || j == m_Num - 1 || k == 0 || k == m_Num - 1) {
                        alpha = 0;
                    } else if (j == 1 || j == m_Num - 2 || k == 1 || k == m_Num - 2) {
                        alpha = edge;
                    } else {
                        alpha = a;
                    }
                }
                f32 x = (f32)j / (f32)(m_Num - 1);
                f32 y = (f32)k / (f32)(m_Num - 1);
                f32 s = u + du * x * m_RateS + m_ShiftS;
                f32 t = v + dv * y * m_RateT + m_ShiftT;
                sceVu0IVECTOR point;
                f32 q;
                int isIn = calcPoint(point, &q, x, y);
                putPacketSt(pReg, s * q, t * q);
                if (!isIn) {
                    clip |= 1;
                }
                putPacketReg(pReg, SCE_GS_SET_RGBAQ(r, g, b, (u8)alpha, *(u32 *)&q), SCE_GS_RGBAQ);
                if (clip & 7) {
                    putPacketReg(pReg, SCE_GS_SET_XYZ(point[0], point[1], point[2] >> 4), SCE_GS_XYZ3);
                } else {
                    putPacketReg(pReg, SCE_GS_SET_XYZ(point[0], point[1], point[2] >> 4), SCE_GS_XYZ2);
                }
                clip <<= 1;
            }
        }
    }
    openTag(pReg, SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1));
    putPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, SCE_GS_PSMZ16S, 0), SCE_GS_ZBUF_1);
    addOt(z, pPacket, 0);
}
