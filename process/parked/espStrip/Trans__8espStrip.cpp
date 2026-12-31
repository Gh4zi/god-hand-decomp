/* 86.05%, 1742 instructions for 1729 (77.68% before). Include: cCamera.h, display.h, texture.h, cModel.h. DisplayTop() belongs into display.h.
   Solved: why 1024, DISPLAY_TOP and DISPLAY_H leave the loop over the points in the first run of loop.c: DisplayTop() and DisplayH() by reference give the two addresses a life of 6 in place of 2,
   `int margin = 0x400;` in the test gives 1024 one of 24. esp37::Trans still matches with these forms, too.
   Left, one cause: 96 (first half) and 13 (second half) have to leave the loop in the second run, 5 (and 13 in the first half) not. Each has 2 savings * life 2, T is 64 and then 61:
   so the loop must have 245 to 256 instructions at that time. Ours has 265 and 266. With a loop shortened by force (252, 253) the code of both corners is the game's but for registers.
   So 10 instructions too many that are gone at the end. What saves some without a change of the code: `int num = m_PointNum; int half = num / 2;` in the arm that uses it (2); `int f = outFlag; if (f & 7)` (2);
   the test and the data of a corner in one do { } while (0) (5 in the second half only; there 96 leaves in the first run already). The first two together with a pointer to the point (`pPoint[0] - pPoint[-1]`, 1)
   and that do { } while (0) reach 256 in the second half, 13 goes out, but the score is lower (79.14%): not understood.
   Proved: outFlag is u8 (the masks 0xFF and 0xFE of the two corners; int gives 0xFF twice). `outFlag |= 1` stands twice for each corner: esp37::Trans, the same code, falls from 100 to 91.5% with one `||`.
   Excluded: the test as an inline function (bool, int, with const int &, with the flag by reference), isInRange(), setters of the address by value or by reference (all make the loop longer).
   `do { } while (0)` around the last lines of a corner: 83.20 to 86.05%, only a hint (in TransSmooth it is worse). side as sceVu0FVECTOR: no (the game clears it).
   Next idea: more of the instructions that vanish (list the loop of the dump `loop` against the code): the copies of the address of `place`, the sums of the counted address. */
inline int &DisplayTop() { return DISPLAY_TOP; } /* belongs into display.h, beside DisplayH() */

void espStrip::Trans() {
    if (m_Flag & FLAG_HIDE) {
        return;
    }
    if (m_pObj && m_pObj->m_ModelFlag & 2 && !isFlag(FLAG_OWN_ALPHA)) {
        return;
    }
    if (m_DivNum != 1) {
        TransSmooth();
        return;
    }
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
            cVec pos = m_pPoint[i];
            if (!(m_StripFlag & STRIP_SECOND_ROW)) {
                if (i == 0) {
                    dir = m_pPoint[1] - m_pPoint[0];
                    width = scale.y;
                } else {
                    dir = m_pPoint[i] - m_pPoint[i - 1];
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
            do {
                if (outFlag & 7) {
                    pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ3;
                } else {
                    pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ2;
                }
                outFlag <<= 1;
            } while (0);
            if (m_StripFlag & STRIP_SECOND_ROW) {
                pos = m_pPoint2[i];
            } else {
                pos = m_pPoint[i];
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
            do {
                if (outFlag & 7) {
                    pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ3;
                } else {
                    pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ2;
                }
                outFlag <<= 1;
            } while (0);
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
        if (m_pEst->m_Flag2 & 0x1000) {
            pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0);
        } else {
            pRegs->frame.data = SCE_GS_SET_FRAME(0x70, DISPLAY_W / 64, 0, 0xFF000000);
        }
        pRegs->frame.addr = SCE_GS_FRAME_1;
        ESP_COLOR color = m_Color * 128.0f;
        color.clamp(0.0f, 255.0f);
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
            cVec pos = m_pPoint[i];
            if (!(m_StripFlag & STRIP_SECOND_ROW)) {
                if (i == 0) {
                    dir = m_pPoint[1] - m_pPoint[0];
                    width = scale.y;
                } else {
                    dir = m_pPoint[i] - m_pPoint[i - 1];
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
            do {
                if (outFlag & 7) {
                    pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ3;
                } else {
                    pPoints->point[i].side[0].xyz.addr = SCE_GS_XYZ2;
                }
                outFlag <<= 1;
            } while (0);
            if (m_StripFlag & STRIP_SECOND_ROW) {
                pos = m_pPoint2[i];
            } else {
                pos = m_pPoint[i];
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
            do {
                if (outFlag & 7) {
                    pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ3;
                } else {
                    pPoints->point[i].side[1].xyz.addr = SCE_GS_XYZ2;
                }
                outFlag <<= 1;
            } while (0);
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
