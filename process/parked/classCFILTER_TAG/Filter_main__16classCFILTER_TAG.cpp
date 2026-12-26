/* main:0x2a0940. 91.5%, 197 of 199 instructions. frame (0xE00) has no saved register: the constant is loaded where it is used; the game keeps it in $s2 from the top
   (addiu $s2, 0xE00; srl $a3, $s2, 5), so the variable had one more use. flagGet: inline u32 flagGet(const u32 &flag, u32 bit) { return flag & bit; } GUESS. */
void classCFILTER_TAG::Filter_main() {
    if (flagGet(Sys.m_StopFlag2, 0x4000000)) {
        return;
    }
    cSys *pSys = &Sys;
    u32 frame = 0xE00;
    beginGif(0, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_TEXA, SCE_GS_SET_TEXA(0, 0, 0x80));
    if (!(m_Work.field_0x000 & 0x1000) && ((m_Work.field_0x000 & 0x80) || (m_Flag & 2) || (m_Work.field_0x000 & 0x4018))) {
        func_00299DE0();
    }
    if (m_Work.field_0x000 & 0x100) {
        drawAfterImage();
    }
    if (m_Work.field_0x000 & 2) {
        func_0029AC10();
    }
    if (m_Work.field_0x000 & 0x20) {
        func_0029BAB8();
    }
    if ((m_Work.field_0x000 & 0x40) && !(m_Work.field_0x000 & 0x1000)) {
        func_0029CE70();
    }
    if ((m_Work.field_0x000 & 0x80) && !(m_Work.field_0x000 & 0x1000)) {
        func_0029DA70();
    }
    if ((m_Work.field_0x000 & 8) && !(m_Work.field_0x000 & 0x1000)) {
        func_0029E8E0();
    }
    if ((m_Work.field_0x000 & 0x4000) && !(m_Work.field_0x000 & 0x1000)) {
        func_002A39A8();
    }
    if ((m_Work.field_0x000 & 0x10) && !(m_Work.field_0x000 & 0x1000)) {
        func_0029E2C0();
    }
    if (m_Flag & 1) {
        func_002A0C60();
    }
    if (m_Flag & 2) {
        func_002A10E8();
    }
    if ((m_Flag & 4) || flagTest(Sys.m_Flag584, 5)) {
        func_002A1640();
    }
    if ((m_Work.field_0x000 & 0x400) || (Sys.m_Flag584 & 0x20000) || (m_Work.field_0x000 & 0x1000)) {
        func_002A1BF8();
    } else {
        field_0x19ada = 0;
        field_0x19ad8 = 0;
    }
    endGif();
    beginGif(1, SCE_GIF_PACKED_AD);
    addReg(SCE_GS_TEXFLUSH, 0xFF);
    addReg(SCE_GS_XYOFFSET_2, *(u64 *)&pSys->m_DBuff.draw12.xyoffset);
    addReg(SCE_GS_ZBUF_2, SCE_GS_SET_ZBUF(0xF8, 0xA, 0));
    addReg(SCE_GS_TEST_2, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2));
    addReg(SCE_GS_SCISSOR_2, SCE_GS_SET_SCISSOR(0, DISPLAY_W - 1, 0, DISPLAY_H - 1));
    addReg(SCE_GS_FRAME_2, SCE_GS_SET_FRAME(frame / 32, DISPLAY_W / 64, 0, 0));
    endGif();
    flush();
}
