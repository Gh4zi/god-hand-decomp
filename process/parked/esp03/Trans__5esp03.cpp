/* 99.70% (94.09% before), 1320 instructions of 1320, compared with the option -mvu0-use-vf0-vf15. Include: cCamera.h, cModel.h, display.h, fpu.h, mtx.h, texture.h.
   Left, only the lines of FRAME (0x1C4 to 0x1D8): the game has `lui a1,DISPLAY_W; li v0,0x4C; li a0,-1; lw v1`, ours `li a1,0x4C; lui v0; li a0,-1; lw v1`.
   What gave the rest: the test of the place as two tests, `if (x ..) { outFlag |= n; } else if (y ..) { outFlag |= n; }`: outFlag counts more uses and gets its register.
   Worse: data in front of addr (99.09%), no `do { } while (0)` (97.58%), it around TEX0 and the addr of FRAME (99.32%), around all four lines (98.71%), around FRAME alone (97.88 and 98.26%), addr of TEX0 first (98.79%).
   Inline functions for TEX0 (97.58%) and for FRAME (99.09 to 99.70%) give nothing better. Next: what ends a part of the schedule behind TEX0 without `do { } while (0)` (a test that folds away?).
   Proved: the corners in blocks with u and v as in esp37::Trans; `first` and outFlag are one variable for both loops; the first loop counts `first++`, the second has `p = j * 6 + first`; the last corner of a ball
   is written twice (a copy too many in the game). */
void esp03::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (!m_pObj || m_pObj->m_ModelFlag & 2) {
        return;
    }
    f32 rate = 1.0f;
    if (m_VanishFrame) {
        rate = (f32)(m_VanishFrame - m_VanishCnt) / (f32)m_VanishFrame;
    }
    u32 pointSize = (m_TubeVertexNum + m_BallVertexNum) * sizeof(ESP_STRIP_PACKET::VERTEX) + 0x30;
    u32 size = (m_TubeVertexNum + m_BallVertexNum) * sizeof(ESP_STRIP_PACKET::VERTEX) + 0xC0;
    ESP_STRIP_PACKET *pPacket;
    if (Sys.m_FrameNo & 1) {
        pPacket = m_pArmPacket[0];
    } else {
        pPacket = m_pArmPacket[1];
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
    do {
        pRegs->tex0.data = cVram_work.getTex0(texNo);
        pRegs->tex0.addr = SCE_GS_TEX0_1;
    } while (0);
    pRegs->frame.addr = SCE_GS_FRAME_1;
    pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0);
    ESP_COLOR color = m_Color * 128.0f;
    color.clamp(0.0f, 255.0f);
    if (m_pObj && !isFlag(FLAG_OWN_ALPHA)) {
        color.a *= m_pObj->getAlpha();
    } else {
        color.a *= rate;
    }
    pRegs->rgbaq.data = SCE_GS_SET_RGBAQ((u8)color.r, (u8)color.g, (u8)color.b, (u8)color.a, PACKET_Q_ONE);
    pRegs->rgbaq.addr = SCE_GS_RGBAQ;
    pRegs->zbuf.data = SCE_GS_SET_ZBUF(0xF8, 0xA, isFlagClear(m_Flag, FLAG_NO_DEPTH_WRITE));
    pRegs->zbuf.addr = SCE_GS_ZBUF_1;
    int w;
    int h;
    getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1].m_Data, &w, &h);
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
        cVec pos;
        if (m_ArmNo == 0) {
            pos = m_pObj->getParts(8)->getWorldTranslation();
        } else {
            pos = m_pObj->getParts(16)->getWorldTranslation();
        }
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
    u32 first;
    int outFlag;
    for (i = 0; i < m_TubeNum; i++) {
        first = i * m_RingPointNum;
        for (j = 0; j < m_SideNum; j++) {
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            outFlag = 0; /* a bit for each corner */
            pos = m_pPoint[first];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 2;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 2;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 2;
                }
            }
            {
                pPoints->point[no].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no].side[0].xyz.addr = SCE_GS_XYZ2;
                f32 u = s;
                pPoints->point[no].side[0].st.s = u * g_EspCornerQ[0];
                f32 v = t;
                pPoints->point[no].side[0].st.t = v * g_EspCornerQ[0];
                pPoints->point[no].side[0].st.addr = SCE_GS_ST;
            }
            pos = m_pPoint[first + 9];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 4;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 4;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 4;
                }
            }
            {
                pPoints->point[no].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no].side[1].xyz.addr = SCE_GS_XYZ2;
                f32 u = s;
                pPoints->point[no].side[1].st.s = u * g_EspCornerQ[2];
                f32 v = t + dt;
                pPoints->point[no].side[1].st.t = v * g_EspCornerQ[2];
                pPoints->point[no].side[1].st.addr = SCE_GS_ST;
            }
            {
                pPoints->point[no + 1].side[1].xyz.addr = SCE_GS_XYZ2;
                pPoints->point[no + 1].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                f32 u = s;
                pPoints->point[no + 1].side[1].st.s = u * g_EspCornerQ[2];
                f32 v = t + dt;
                pPoints->point[no + 1].side[1].st.t = v * g_EspCornerQ[2];
                pPoints->point[no + 1].side[1].st.addr = SCE_GS_ST;
            }
            pos = m_pPoint[first + 1];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 8;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 8;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 8;
                }
            }
            {
                pPoints->point[no + 1].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 1].side[0].xyz.addr = SCE_GS_XYZ2;
                f32 u = s + ds;
                pPoints->point[no + 1].side[0].st.s = u * g_EspCornerQ[1];
                f32 v = t;
                pPoints->point[no + 1].side[0].st.t = v * g_EspCornerQ[1];
                pPoints->point[no + 1].side[0].st.addr = SCE_GS_ST;
            }
            {
                pPoints->point[no + 2].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 2].side[0].xyz.addr = SCE_GS_XYZ2;
                f32 u = s + ds;
                pPoints->point[no + 2].side[0].st.s = u * g_EspCornerQ[1];
                f32 v = t;
                pPoints->point[no + 2].side[0].st.t = v * g_EspCornerQ[1];
                pPoints->point[no + 2].side[0].st.addr = SCE_GS_ST;
            }
            pos = m_pPoint[first + 10];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 16;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 16;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 16;
                }
            }
            {
                pPoints->point[no + 2].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 2].side[1].xyz.addr = SCE_GS_XYZ2;
                f32 u = s + ds;
                pPoints->point[no + 2].side[1].st.s = u * g_EspCornerQ[3];
                f32 v = t + dt;
                pPoints->point[no + 2].side[1].st.t = v * g_EspCornerQ[3];
                pPoints->point[no + 2].side[1].st.addr = SCE_GS_ST;
            }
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
    for (i = 0; i < m_BallNum; i++) {
        first = m_BallQuadNum * 6 * i;
        for (j = 0; j < m_BallQuadNum; j++) {
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            outFlag = 0; /* a bit for each corner */
            u32 p = j * 6 + first;
            pos = m_pPoint2[p];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 2;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 2;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 2;
                }
            }
            {
                pPoints->point[no].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no].side[0].xyz.addr = SCE_GS_XYZ2;
                f32 u = s;
                pPoints->point[no].side[0].st.s = u * g_EspCornerQ[0];
                f32 v = t;
                pPoints->point[no].side[0].st.t = v * g_EspCornerQ[0];
                pPoints->point[no].side[0].st.addr = SCE_GS_ST;
            }
            pos = m_pPoint2[p + 1];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 4;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 4;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 4;
                }
            }
            {
                pPoints->point[no].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no].side[1].xyz.addr = SCE_GS_XYZ2;
                f32 u = s;
                pPoints->point[no].side[1].st.s = u * g_EspCornerQ[2];
                f32 v = t + dt;
                pPoints->point[no].side[1].st.t = v * g_EspCornerQ[2];
                pPoints->point[no].side[1].st.addr = SCE_GS_ST;
            }
            {
                pPoints->point[no + 1].side[1].xyz.addr = SCE_GS_XYZ2;
                pPoints->point[no + 1].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                f32 u = s;
                pPoints->point[no + 1].side[1].st.s = u * g_EspCornerQ[2];
                f32 v = t + dt;
                pPoints->point[no + 1].side[1].st.t = v * g_EspCornerQ[2];
                pPoints->point[no + 1].side[1].st.addr = SCE_GS_ST;
            }
            pos = m_pPoint2[p + 2];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 8;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 8;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 8;
                }
            }
            {
                pPoints->point[no + 1].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 1].side[0].xyz.addr = SCE_GS_XYZ2;
                f32 u = s + ds;
                pPoints->point[no + 1].side[0].st.s = u * g_EspCornerQ[1];
                f32 v = t;
                pPoints->point[no + 1].side[0].st.t = v * g_EspCornerQ[1];
                pPoints->point[no + 1].side[0].st.addr = SCE_GS_ST;
            }
            {
                pPoints->point[no + 2].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 2].side[0].xyz.addr = SCE_GS_XYZ2;
                f32 u = s + ds;
                pPoints->point[no + 2].side[0].st.s = u * g_EspCornerQ[1];
                f32 v = t;
                pPoints->point[no + 2].side[0].st.t = v * g_EspCornerQ[1];
                pPoints->point[no + 2].side[0].st.addr = SCE_GS_ST;
            }
            pos = m_pPoint2[p + 5];
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 16;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                if (x < 0x400 - DISPLAY_W / 2 || x > DISPLAY_W - DISPLAY_W / 2 + 0xC00) {
                    outFlag |= 16;
                } else if (y < DISPLAY_TOP - 0x400 || y > DISPLAY_TOP + DISPLAY_H + 0x400) {
                    outFlag |= 16;
                }
            }
            {
                pPoints->point[no + 2].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 2].side[1].xyz.addr = SCE_GS_XYZ2;
                pPoints->point[no + 2].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
                pPoints->point[no + 2].side[1].xyz.addr = SCE_GS_XYZ2;
                f32 u = s + ds;
                pPoints->point[no + 2].side[1].st.s = u * g_EspCornerQ[3];
                f32 v = t + dt;
                pPoints->point[no + 2].side[1].st.t = v * g_EspCornerQ[3];
                pPoints->point[no + 2].side[1].st.addr = SCE_GS_ST;
            }
            if (outFlag) {
                pPoints->point[no].side[0].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no].side[1].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 1].side[0].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 1].side[1].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 2].side[0].xyz.addr = SCE_GS_XYZ3;
                pPoints->point[no + 2].side[1].xyz.addr = SCE_GS_XYZ3;
            }
            no += 3;
        }
    }
    u64 *pReg = (u64 *)&pPacket->points.point[no];
    putPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, 0xA, 0), SCE_GS_ZBUF_1);
    putPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0), SCE_GS_FRAME_1);
    addOt(z, pPacket, 0);
}
