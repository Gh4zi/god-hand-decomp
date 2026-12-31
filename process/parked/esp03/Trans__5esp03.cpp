/* 66.42%, 1325 instructions for 1320, 132 blocks for 132: written from the draft and from esp37::Trans, compiled once, not worked on. Include: cCamera.h, display.h, fpu.h, mtx.h, texture.h.
   Stack of the game: colour 0x00, pos 0x10, mtx 0x20, screen 0x60, place 0x70, w and h 0xC0, the packet 0xC8, its points 0xCC, z 0xD0, j 0xD4, no 0xD8, first 0xDC. `pos` is one variable for the depth and for both loops,
   set to its start value a second time in front of the loops. The place for the depth comes from getParts() like in update: solve that one first. */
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
    pRegs->tex0.data = cVram_work.getTex0(texNo);
    pRegs->tex0.addr = SCE_GS_TEX0_1;
    pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0);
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
    cVec pos;
    cMatrix mtx;
    sceVu0FVECTOR screen;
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
        sceVu0ApplyMatrix(screen, mtx, pos);
        f32 w = screen[3];
        if (w < 1.0f) {
            w = 1.0f;
        }
        z = (int)w;
    }
    u32 i;
    u32 j;
    int no = 0;
    for (i = 0; i < m_TubeNum; i++) {
        u32 first = i * m_RingPointNum;
        for (j = 0; j < m_SideNum; j++) {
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
    for (i = 0; i < m_BallNum; i++) {
        u32 first = i * 6 * m_BallQuadNum;
        for (j = 0; j < m_BallQuadNum; j++) {
            sceVu0IVECTOR place;
            int outFlag = 0; /* a bit for each corner */
            pos = m_pPoint2[first + j * 6];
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
            pos = m_pPoint2[first + j * 6 + 1];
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
            pos = m_pPoint2[first + j * 6 + 2];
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
            pos = m_pPoint2[first + j * 6 + 5];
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
        }
    }
    u64 *pReg = (u64 *)&pPacket->points.point[no];
    putPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, 0xA, 0), SCE_GS_ZBUF_1);
    putPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0), SCE_GS_FRAME_1);
    addOt(z, pPacket, 0);
}
