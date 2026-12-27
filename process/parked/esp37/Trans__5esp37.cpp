/* 97.25%, 874 instructions of 874, 26 rows, two registers swapped: the address of g_EspCornerQ gets $s4, needs $s5; the place in m_pPoint (first * 16) gets $s5, needs $s4.
   lreg.py: 240.2 (32 refs, 666) against 234.6 (20 refs, 341): the counter has to begin at most 8 instructions nearer to the loop, or the address needs a longer life.
   Excluded: first as int or u32, its declaration, `first + j`, counting in the head of the loop or before `no += 3`, a pointer to g_EspCornerQ, `no` and `j` in other orders.
   permute.py: `pos = m_pPoint[first + 9]` two statements earlier puts both registers right and costs one lwc1 (98.51%, 875): only a hint.
   With SCE_GS_XYZ2 written before the data only at [no + 1].side[1] two rows more are right. Next idea: the four corners written by a macro or another order of st and xyz.
   Cause (dump -dL): %hi(g_EspCornerQ) goes out of the loop over i in ours (`regno 1001 (life 6), savings 2 moved`: 1 of its own and 5 of the use with [0]) and is made again in front of the loop over j, where the
   game has the pair `lui $v0; addiu $s5, $v0`. That makes the life of the address 8 instructions shorter. Needed: the use with [0] one step shorter, a longer body of the loop over i, or a [0] that does not count.
   Excluded: st written by an inline function (f32 by value or reference, pointer: 87 to 91%; the number of the corner: 96.45%), a pointer or reference to the first corner, its st or the point, both products in one statement, t in front of s.
   Include: cCamera.h, display.h, mtx.h, texture.h. */
void esp37::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_pObj && m_pObj->m_ModelFlag & 2 && !isFlag(FLAG_OWN_ALPHA)) {
        return;
    }
    f32 rate = 1.0f;
    if (m_VanishFrame) {
        rate = (f32)(m_VanishFrame - m_VanishCnt) / (f32)m_VanishFrame;
    }
    u32 pointSize = m_VertexNum * sizeof(ESP_STRIP_PACKET::VERTEX) + 0x30;
    u32 size = m_VertexNum * sizeof(ESP_STRIP_PACKET::VERTEX) + 0xC0;
    ESP_STRIP_PACKET *pPacket;
    if (Sys.m_FrameNo & 1) {
        pPacket = m_pTubePacket[0];
    } else {
        pPacket = m_pTubePacket[1];
    }
    u32 qwc = (size >> 4) - 1;
    pPacket->vif[0] = VIF1_NOP;
    pPacket->dma = DMA_TAG_CNT | qwc;
    pPacket->vif[1] = VIF1_DIRECT | qwc;
    ESP_STRIP_REGS *pRegs = &pPacket->regs;
    pRegs->gif = SCE_GIF_SET_TAG(7, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
    pRegs->gifRegs[0] = SCE_GIF_PACKED_AD;
    pRegs->gifRegs[1] = 0;
    if (m_Flag & 0x1000) {
        pRegs->test.data = SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, 1);
    } else {
        pRegs->test.data = SCE_GS_SET_TEST(0, 6, 0, 0, 0, 0, 1, 2);
    }
    pRegs->test.addr = SCE_GS_TEST_1;
    setAlphaReg(&pRegs->alpha);
    pRegs->clamp.data = 0;
    pRegs->clamp.addr = SCE_GS_CLAMP_1;
    int texNo = cVram_work.load(m_pTim2, 1);
    pRegs->tex0.data = cVram_work.getTex0(texNo);
    pRegs->tex0.addr = SCE_GS_TEX0_1;
    if (m_pEst->m_Flag2 & 0x1000) {
        pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0);
    } else {
        pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0xFF000000);
    }
    pRegs->frame.addr = SCE_GS_FRAME_1;
    ESP_COLOR color = m_Color * 128.0f;
    color.clamp(0.0f, 255.0f);
    if (m_pObj && !isFlag(FLAG_OWN_ALPHA)) {
        color.a *= m_pObj->getAlpha();
    } else {
        color.a *= rate;
    }
    pRegs->rgbaq.data = SCE_GS_SET_RGBAQ((u8)color.r, (u8)color.g, (u8)color.b, (u8)color.a, PACKET_Q_ONE);
    pRegs->rgbaq.addr = SCE_GS_RGBAQ;
    pRegs->zbuf.data = SCE_GS_SET_ZBUF(0xF8, 0xA, 1);
    pRegs->zbuf.addr = SCE_GS_ZBUF_1;
    int w;
    int h;
    getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1], &w, &h);
    f32 ds = (f32)(w / m_PatCols) / w;
    f32 dt = (f32)(h / m_PatRows) / h;
    f32 s = m_PatPicNo % m_PatCols * ds;
    f32 t = m_PatPicNo / m_PatCols * dt;
    if (m_Flag & FLAG_FLIP_S) {
        s += ds;
        ds = -ds;
    }
    if (m_Flag & FLAG_FLIP_T) {
        t += dt;
        dt = -dt;
    }
    ESP_STRIP_PACKET::POINTS *pPoints = &pPacket->points;
    pPoints->gif = SCE_GIF_SET_TAG(((pointSize >> 4) - 1) | 0x8000, 0, 1, SCE_GS_PRIM_TRI | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
    pPoints->gifRegs[0] = SCE_GIF_PACKED_AD;
    pPoints->gifRegs[1] = 0;
    cMatrix mtx;
    MtxCopy(mtx, CamWork()->m_ScreenMtx);
    int z;
    {
        cVec pos = getWorldTranslation();
        if (m_DepthOffset != 0.0f) {
            cVec way = pos - CamWork()->m_Pos;
            pos += way.normalize() * m_DepthOffset;
        }
        sceVu0FVECTOR screen;
        sceVu0ApplyMatrix(screen, mtx, pos);
        f32 w = screen[3];
        if (w < 1.0f) {
            w = 1.0f;
        }
        z = (int)w;
    }
    cVec pos;
    u32 i;
    u32 j;
    int no = 0;
    for (i = 0; i < m_TubeNum; i++) {
        u32 first = i * m_RingPointNum;
        for (j = 0; j < m_SideNum; j++) {
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            int outFlag = 0; /* a bit for each corner */
            pos = m_pPoint[first];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 2;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00 || y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 2;
                }
            }
            pPoints->point[no].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            pPoints->point[no].side[0].xyz.addr = SCE_GS_XYZ2;
            pPoints->point[no].side[0].st.s = s * g_EspCornerQ[0];
            pPoints->point[no].side[0].st.t = t * g_EspCornerQ[0];
            pPoints->point[no].side[0].st.addr = SCE_GS_ST;
            pos = m_pPoint[first + 9];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 4;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00 || y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 4;
                }
            }
            pPoints->point[no].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            pPoints->point[no].side[1].xyz.addr = SCE_GS_XYZ2;
            pPoints->point[no].side[1].st.s = s * g_EspCornerQ[2];
            pPoints->point[no].side[1].st.t = (t + dt) * g_EspCornerQ[2];
            pPoints->point[no].side[1].st.addr = SCE_GS_ST;
            pPoints->point[no + 1].side[1].xyz.addr = SCE_GS_XYZ2;
            pPoints->point[no + 1].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            pPoints->point[no + 1].side[1].st.s = s * g_EspCornerQ[2];
            pPoints->point[no + 1].side[1].st.t = (t + dt) * g_EspCornerQ[2];
            pPoints->point[no + 1].side[1].st.addr = SCE_GS_ST;
            pos = m_pPoint[first + 1];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 8;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00 || y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 8;
                }
            }
            pPoints->point[no + 1].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            pPoints->point[no + 1].side[0].xyz.addr = SCE_GS_XYZ2;
            pPoints->point[no + 1].side[0].st.s = (s + ds) * g_EspCornerQ[1];
            pPoints->point[no + 1].side[0].st.t = t * g_EspCornerQ[1];
            pPoints->point[no + 1].side[0].st.addr = SCE_GS_ST;
            pPoints->point[no + 2].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            pPoints->point[no + 2].side[0].xyz.addr = SCE_GS_XYZ2;
            pPoints->point[no + 2].side[0].st.s = (s + ds) * g_EspCornerQ[1];
            pPoints->point[no + 2].side[0].st.t = t * g_EspCornerQ[1];
            pPoints->point[no + 2].side[0].st.addr = SCE_GS_ST;
            pos = m_pPoint[first + 10];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 16;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00 || y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 16;
                }
            }
            pPoints->point[no + 2].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            pPoints->point[no + 2].side[1].xyz.addr = SCE_GS_XYZ2;
            pPoints->point[no + 2].side[1].st.s = (s + ds) * g_EspCornerQ[3];
            pPoints->point[no + 2].side[1].st.t = (t + dt) * g_EspCornerQ[3];
            pPoints->point[no + 2].side[1].st.addr = SCE_GS_ST;
            if (outFlag) {
                pPoints->point[no].side[0].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no].side[1].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 1].side[0].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 1].side[1].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 2].side[0].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 2].side[1].xyz.addr = SCE_GS_XYZ3;
            }
            no += 3;
            first++;
        }
    }
    u64 *pReg = (u64 *)&pPacket->points.point[no];
    putPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, 0xA, 0), SCE_GS_ZBUF_1);
    putPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0), SCE_GS_FRAME_1);
    addOt(z, pPacket, 0);
}
