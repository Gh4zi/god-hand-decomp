/* 10.93% (all of it moves with the order), 231 of 247 instructions. Proven: `db = &Sys.m_DBuff` in a local ($fp), the fields of sceGsDisplay are u32 (`lw; andi`, `dsll 20; dsra32 0`), FBW is (DISPLAY_OUT_W + 63) / 64.
   Stuck: in the game the address of Sys is made anew three times (for m_DispX and m_BgColor, for m_DispY, for m_Unknown578) and -0x1000 twice, and two values lie on the stack: these are values that found no register and are made again.
   Here &Sys is db - 0x220. Next: the order of the groups; the game loads first disp[0].DX, disp[1].DX, the colour, disp[0].dispfb, m_DispY, draw01, draw02, disp[1].dispfb, draw11, draw12, DISPLAY_PSM, zbuf 01, 02, 12, smode2 0, 1, zbuf 11. */
void setDispEnv() {
    sceGsDBuffDc *db = &Sys.m_DBuff;
    sceGsSetDefDBuffDc(db, SCE_GS_PSMCT32, DISPLAY_W, DISPLAY_H, 2, SCE_GS_PSMZ16S, 1);
    db->disp[0].display.DX += Sys.m_DispX;
    db->disp[1].display.DX += Sys.m_DispX;
    *(u64 *)&db->clear0.rgbaq = SCE_GS_SET_RGBAQ(Sys.m_BgColor & 0xFF, (Sys.m_BgColor & 0xFF00) >> 8, (Sys.m_BgColor >> 16) & 0xFF, 0, 0x3F800000);
    *(u64 *)&db->clear1.rgbaq = SCE_GS_SET_RGBAQ(Sys.m_BgColor & 0xFF, (Sys.m_BgColor & 0xFF00) >> 8, (Sys.m_BgColor >> 16) & 0xFF, 0, 0x3F800000);
    db->disp[0].dispfb.FBP = 0;
    db->disp[1].dispfb.FBP = 0;
    db->draw01.frame.FBP = 0x70;
    db->draw02.frame.FBP = 0x70;
    db->draw11.frame.FBP = 0x70;
    db->draw12.frame.FBP = 0x70;
    db->disp[0].display.DY += Sys.m_DispY;
    db->disp[1].display.DY += Sys.m_DispY;
    db->disp[0].dispfb.PSM = DISPLAY_PSM;
    db->disp[1].dispfb.PSM = DISPLAY_PSM;
    db->draw01.frame.PSM = SCE_GS_PSMCT32;
    db->draw02.frame.PSM = SCE_GS_PSMCT32;
    db->draw11.frame.PSM = SCE_GS_PSMCT32;
    db->draw12.frame.PSM = SCE_GS_PSMCT32;
    db->draw01.zbuf.ZBP = 0xF8;
    db->draw02.zbuf.ZBP = 0xF8;
    db->draw11.zbuf.ZBP = 0xF8;
    db->draw12.zbuf.ZBP = 0xF8;
    db->disp[0].smode2.FFMD = 0;
    db->disp[1].smode2.FFMD = 0;
    if (Sys.isType578()) {
        db->disp[0].display.MAGH = 5;
        db->disp[1].display.MAGH = 5;
        db->disp[0].display.MAGV = 0;
        db->disp[1].display.MAGV = 0;
        db->disp[0].display.DW = DISPLAY_OUT_W * 6 - 1;
        db->disp[1].display.DW = DISPLAY_OUT_W * 6 - 1;
        db->disp[0].display.DH = DISPLAY_OUT_H - 1;
        db->disp[1].display.DH = DISPLAY_OUT_H - 1;
        db->disp[0].dispfb.FBW = (DISPLAY_OUT_W + 63) / 64;
        db->disp[1].dispfb.FBW = (DISPLAY_OUT_W + 63) / 64;
        db->disp[0].display.DX -= 50;
        db->disp[1].display.DX -= 50;
    }
}
