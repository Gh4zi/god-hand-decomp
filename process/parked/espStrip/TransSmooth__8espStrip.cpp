/* 85.35%, 1741 instructions for 1722 (82.94% before): the text of Trans with getSmoothPoint; the colour is made before FRAME_1. Here `li 96; madd` in the loop is right.
   DisplayTop(), DisplayH() by reference and `margin` as in Trans__8espStrip.cpp (its head has the calculation and what is left; include as there): 1024, DISPLAY_TOP and DISPLAY_H now leave the loop as in the game,
   96, 13 and 5 stay, also right: the loop has 282 and 283 instructions in the second run, more than 256.
   Open: registers of the loop and the places behind it. `do { } while (0)` around the end of a corner: 84.54%, no. */
inline int &DisplayTop() { return DISPLAY_TOP; } /* belongs into display.h, beside DisplayH() */

void espStrip::TransSmooth() {
    f32 rate = getFadeRate();
    if (m_StripFlag & STRIP_COLORS) {
        u32 pointSize = m_PointNum * sizeof(ESP_STRIP_COLOR_PACKET::POINT) + 0x30;
        u32 size = m_PointNum * sizeof(ESP_STRIP_COLOR_PACKET::POINT) + 0xC0;
        ESP_STRIP_COLOR_PACKET *pPacket;
        if (Sys.m_FrameNo & 1) {
            pPacket = m_pColorPacket[0];
        } else {
            pPacket = m_pColorPacket[1];
        }
        u32 qwc = (size >> 4) - 1;
        pPacket->vif[0] = VIF1_NOP;
        pPacket->dma = DMA_TAG_CNT | qwc;
        pPacket->vif[1] = VIF1_DIRECT | qwc;
        ESP_STRIP_REGS *pRegs = &pPacket->regs;
        pRegs->gif = SCE_GIF_SET_TAG(7, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
        pRegs->gifRegs[0] = SCE_GIF_PACKED_AD;
        pRegs->gifRegs[1] = 0;
        if (m_Flag & 0x1000) {
            pRegs->test.data = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1);
        } else {
            pRegs->test.data = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
        }
        pRegs->test.addr = SCE_GS_TEST_1;
        setAlphaReg(&pRegs->alpha);
        pRegs->clamp.data = 0;
        pRegs->clamp.addr = SCE_GS_CLAMP_1;
        int type = field_0x101 >= 3 ? 2 : 1;
        int texNo = cVram_work.load(m_pTim2, type);
        pRegs->tex0.data = cVram_work.getTex0(texNo);
        pRegs->tex0.addr = SCE_GS_TEX0_1;
        ESP_COLOR color = m_Color * 128.0f;
        color.clamp(0.0f, 255.0f);
        if (m_pEst->m_Flag2 & 0x1000) {
            pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0);
        } else {
            pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0xFF000000);
        }
        pRegs->frame.addr = SCE_GS_FRAME_1;
        if (m_pObj && !isFlag(FLAG_OWN_ALPHA)) {
            color.a *= m_pObj->getAlpha();
        } else {
            color.a *= rate;
        }
        pRegs->rgbaq.data = SCE_GS_SET_RGBAQ((u8)color.r, (u8)color.g, (u8)color.b, (u8)color.a, PACKET_Q_ONE);
        pRegs->rgbaq.addr = SCE_GS_RGBAQ;
        bool isMasked = isFlagClear(m_Flag, 0x80000);
        pRegs->zbuf.data = SCE_GS_SET_ZBUF(0xF8, 0xA, isMasked);
        pRegs->zbuf.addr = SCE_GS_ZBUF_1;
        ESP_STRIP_COLOR_PACKET::POINTS *pPoints = &pPacket->points;
        pPoints->gif = SCE_GIF_SET_TAG(((pointSize >> 4) - 1) | 0x8000, 0, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
        pPoints->gifRegs[0] = SCE_GIF_PACKED_AD;
        pPoints->gifRegs[1] = 0;
        bool isDepth = isFlagOn(m_Flag, FLAG_DEPTH);
        cMatrix mtx;
        if (isDepth) {
            MtxCopy(mtx, CamWork()->m_ScreenMtx);
        } else {
            mtx.setUnit();
            mtx.m[3][0] = 0x800 - DISPLAY_W / 2;
            mtx.m[3][1] = 0x800 - DISPLAY_H / 2;
        }
        cVec scale = getLocalScale();
        cVec camera = CamWork()->m_Pos;
        cVec side;
        cVec eye;
        cVec dir;
        f32 width = scale.y;
        f32 step = (scale.x - scale.y) / m_PointNum;
        if (m_StripFlag & STRIP_THIN_ENDS) {
            step *= 2.0f;
        }
        if (!isDepth) {
            eye.x = 0.0f;
            eye.y = 0.0f;
            eye.z = 1.0f;
        }
        int z;
        {
            cVec pos = m_pPoint[0];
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
            z += 50;
        }
        u8 outFlag = 6; /* a bit for each of the last three corners */
        for (int i = 0; i < m_PointNum; i++) {
            cVec pos;
            getSmoothPoint(m_pPoint, pos, i);
            if (!(m_StripFlag & STRIP_SECOND_ROW)) {
                if (i == 0) {
                    cVec next;
                    cVec last;
                    getSmoothPoint(m_pPoint, next, 1);
                    getSmoothPoint(m_pPoint, last, 0);
                    dir = next - last;
                    width = scale.y;
                } else {
                    cVec next;
                    cVec last;
                    getSmoothPoint(m_pPoint, next, i);
                    getSmoothPoint(m_pPoint, last, i - 1);
                    dir = next - last;
                    if (m_StripFlag & STRIP_THIN_ENDS) {
                        if (i < m_PointNum / 2) {
                            width += step;
                        } else {
                            width -= step;
                            if (width < 0.0f) {
                                width = 0.0f;
                            }
                        }
                    } else {
                        width += step;
                    }
                }
                if (isDepth) {
                    eye = pos - camera;
                }
                sceVu0OuterProduct(side, eye, dir);
                sceVu0Normalize(side, side);
                sceVu0ScaleVector(side, side, width);
                pos.x -= side.x;
                pos.y -= side.y;
                pos.z -= side.z;
            }
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 1;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                int margin = 0x400;
                if (x < margin - DisplayW() / 2 || x > DisplayW() - DisplayW() / 2 + 0x800 + margin || y < DisplayTop() - margin || y > DisplayTop() + DisplayH() + margin) {
                    outFlag |= 1;
                }
            }
            pPoints->point[i].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & 7) {
                pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ3;
            } else {
                pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ2;
            }
            outFlag <<= 1;
            if (m_StripFlag & STRIP_SECOND_ROW) {
                getSmoothPoint(m_pPoint2, pos, i);
            } else {
                getSmoothPoint(m_pPoint, pos, i);
                pos.x += side.x;
                pos.y += side.y;
                pos.z += side.z;
            }
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 1;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                int margin = 0x400;
                if (x < margin - DisplayW() / 2 || x > DisplayW() - DisplayW() / 2 + 0x800 + margin || y < DisplayTop() - margin || y > DisplayTop() + DisplayH() + margin) {
                    outFlag |= 1;
                }
            }
            pPoints->point[i].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & 7) {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ3;
            } else {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ2;
            }
            outFlag <<= 1;
        }
        if (m_StripFlag & STRIP_PICTURE) {
            int w;
            int h;
            getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1].m_Data, &w, &h);
            f32 ds = (f32)(w / m_PatCols) / w;
            f32 dt = (f32)(h / m_PatRows) / h;
            f32 s = m_PatPicNo % m_PatCols * ds;
            f32 t = m_PatPicNo / m_PatCols * dt;
            f32 scroll = m_Scroll * dt;
            if (m_Flag & FLAG_FLIP_S) {
                s += ds;
                ds = -ds;
            }
            if (m_Flag & FLAG_FLIP_T) {
                t += dt;
                dt = -dt;
            }
            for (int i = 0; i < m_PointNum; i++) {
                pPacket->points.point[i].side[0].st.s = s;
                pPacket->points.point[i].side[0].st.addr = SCE_GS_ST;
                pPacket->points.point[i].side[1].st.s = s + ds;
                pPacket->points.point[i].side[1].st.addr = SCE_GS_ST;
                pPacket->points.point[i].side[0].st.t = pPacket->points.point[i].side[1].st.t = scroll + t + dt * i / (m_PointNum - 1) * m_RepeatT;
            }
        }
        u64 *pReg = (u64 *)&pPacket->points.point[m_PointNum];
        putPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, 0xA, 0), SCE_GS_ZBUF_1);
        putPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0), SCE_GS_FRAME_1);
        addOt(z, pPacket, 0);
    } else {
        u32 pointSize = m_PointNum * sizeof(ESP_STRIP_PACKET::POINT) + 0x30;
        u32 size = m_PointNum * sizeof(ESP_STRIP_PACKET::POINT) + 0xC0;
        ESP_STRIP_PACKET *pPacket;
        if (Sys.m_FrameNo & 1) {
            pPacket = m_pPacket[0];
        } else {
            pPacket = m_pPacket[1];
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
            pRegs->test.data = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 1);
        } else {
            pRegs->test.data = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
        }
        pRegs->test.addr = SCE_GS_TEST_1;
        setAlphaReg(&pRegs->alpha);
        pRegs->clamp.data = 0;
        pRegs->clamp.addr = SCE_GS_CLAMP_1;
        int type = field_0x101 >= 3 ? 2 : 1;
        int texNo = cVram_work.load(m_pTim2, type);
        pRegs->tex0.data = cVram_work.getTex0(texNo);
        pRegs->tex0.addr = SCE_GS_TEX0_1;
        ESP_COLOR color = m_Color * 128.0f;
        color.clamp(0.0f, 255.0f);
        if (m_pEst->m_Flag2 & 0x1000) {
            pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0);
        } else {
            pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0xFF000000);
        }
        pRegs->frame.addr = SCE_GS_FRAME_1;
        if (m_pObj && !isFlag(FLAG_OWN_ALPHA)) {
            if (m_pObj->m_ModelFlag & 2) {
                color.a = 0.0f;
            } else {
                color.a *= m_pObj->getAlpha();
            }
        } else {
            color.a *= rate;
        }
        pRegs->rgbaq.data = SCE_GS_SET_RGBAQ((u8)color.r, (u8)color.g, (u8)color.b, (u8)color.a, PACKET_Q_ONE);
        pRegs->rgbaq.addr = SCE_GS_RGBAQ;
        bool isMasked = isFlagClear(m_Flag, 0x80000);
        pRegs->zbuf.data = SCE_GS_SET_ZBUF(0xF8, 0xA, isMasked);
        pRegs->zbuf.addr = SCE_GS_ZBUF_1;
        ESP_STRIP_PACKET::POINTS *pPoints = &pPacket->points;
        pPoints->gif = SCE_GIF_SET_TAG(((pointSize >> 4) - 1) | 0x8000, 0, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_TME | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1);
        pPoints->gifRegs[0] = SCE_GIF_PACKED_AD;
        pPoints->gifRegs[1] = 0;
        bool isDepth = isFlagOn(m_Flag, FLAG_DEPTH);
        cMatrix mtx;
        if (isDepth) {
            MtxCopy(mtx, CamWork()->m_ScreenMtx);
        } else {
            mtx.setUnit();
            mtx.m[3][0] = 0x800 - DISPLAY_W / 2;
            mtx.m[3][1] = 0x800 - DISPLAY_H / 2;
        }
        cVec scale = getLocalScale();
        cVec camera = CamWork()->m_Pos;
        cVec side;
        cVec eye;
        cVec dir;
        f32 width = scale.y;
        f32 step = (scale.x - scale.y) / m_PointNum;
        if (m_StripFlag & STRIP_THIN_ENDS) {
            step *= 2.0f;
        }
        if (!isDepth) {
            eye.x = 0.0f;
            eye.y = 0.0f;
            eye.z = 1.0f;
        }
        int z;
        {
            cVec pos = m_pPoint[0];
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
            z += 50;
        }
        u8 outFlag = 6; /* a bit for each of the last three corners */
        for (int i = 0; i < m_PointNum; i++) {
            cVec pos;
            getSmoothPoint(m_pPoint, pos, i);
            if (!(m_StripFlag & STRIP_SECOND_ROW)) {
                if (i == 0) {
                    cVec next;
                    cVec last;
                    getSmoothPoint(m_pPoint, next, 1);
                    getSmoothPoint(m_pPoint, last, 0);
                    dir = next - last;
                    width = scale.y;
                } else {
                    cVec next;
                    cVec last;
                    getSmoothPoint(m_pPoint, next, i);
                    getSmoothPoint(m_pPoint, last, i - 1);
                    dir = next - last;
                    if (m_StripFlag & STRIP_THIN_ENDS) {
                        if (i < m_PointNum / 2) {
                            width += step;
                        } else {
                            width -= step;
                            if (width < 0.0f) {
                                width = 0.0f;
                            }
                        }
                    } else {
                        width += step;
                    }
                }
                if (isDepth) {
                    eye = pos - camera;
                }
                sceVu0OuterProduct(side, eye, dir);
                sceVu0Normalize(side, side);
                sceVu0ScaleVector(side, side, width);
                pos.x -= side.x;
                pos.y -= side.y;
                pos.z -= side.z;
            }
            sceVu0FVECTOR screen;
            sceVu0IVECTOR place;
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 1;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                int margin = 0x400;
                if (x < margin - DisplayW() / 2 || x > DisplayW() - DisplayW() / 2 + 0x800 + margin || y < DisplayTop() - margin || y > DisplayTop() + DisplayH() + margin) {
                    outFlag |= 1;
                }
            }
            pPoints->point[i].side[0].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & 7) {
                pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ3;
            } else {
                pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ2;
            }
            outFlag <<= 1;
            if (m_StripFlag & STRIP_SECOND_ROW) {
                getSmoothPoint(m_pPoint2, pos, i);
            } else {
                getSmoothPoint(m_pPoint, pos, i);
                pos.x += side.x;
                pos.y += side.y;
                pos.z += side.z;
            }
            sceVu0ApplyMatrix(screen, mtx, pos);
            sceVu0DivVector(screen, screen, screen[3]);
            sceVu0FTOI4Vector(place, screen);
            if (place[2] < 0) {
                outFlag |= 1;
            } else {
                int x = place[0] >> 4;
                int y = place[1] >> 4;
                int margin = 0x400;
                if (x < margin - DisplayW() / 2 || x > DisplayW() - DisplayW() / 2 + 0x800 + margin || y < DisplayTop() - margin || y > DisplayTop() + DisplayH() + margin) {
                    outFlag |= 1;
                }
            }
            pPoints->point[i].side[1].xyz.data = SCE_GS_SET_XYZ(place[0], place[1], place[2] >> 4);
            if (outFlag & 7) {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ3;
            } else {
                pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ2;
            }
            outFlag <<= 1;
        }
        if (m_StripFlag & STRIP_PICTURE) {
            int w;
            int h;
            getTex0Size(&cVram_work.m_Tex0[texNo][Sys.m_FrameNo & 1].m_Data, &w, &h);
            f32 ds = (f32)(w / m_PatCols) / w;
            f32 dt = (f32)(h / m_PatRows) / h;
            f32 s = m_PatPicNo % m_PatCols * ds;
            f32 t = m_PatPicNo / m_PatCols * dt;
            f32 scroll = m_Scroll * dt;
            if (m_Flag & FLAG_FLIP_S) {
                s += ds;
                ds = -ds;
            }
            if (m_Flag & FLAG_FLIP_T) {
                t += dt;
                dt = -dt;
            }
            for (int i = 0; i < m_PointNum; i++) {
                pPacket->points.point[i].side[0].st.s = s;
                pPacket->points.point[i].side[0].st.t = scroll + t + dt * i / (m_PointNum - 1) * m_RepeatT;
                pPacket->points.point[i].side[0].st.addr = SCE_GS_ST;
                pPacket->points.point[i].side[1].st.s = s + ds;
                pPacket->points.point[i].side[1].st.t = scroll + t + dt * i / (m_PointNum - 1) * m_RepeatT;
                pPacket->points.point[i].side[1].st.addr = SCE_GS_ST;
            }
        }
        u64 *pReg = (u64 *)&pPacket->points.point[m_PointNum];
        putPacketReg(pReg, SCE_GS_SET_ZBUF(0xF8, 0xA, 0), SCE_GS_ZBUF_1);
        putPacketReg(pReg, SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0), SCE_GS_FRAME_1);
        addOt(z, pPacket, 0);
    }
}
