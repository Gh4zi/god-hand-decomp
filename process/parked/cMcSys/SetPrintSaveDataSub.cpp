/* 97.6%: one addiu is missing; not tried further */
void cMcSys::SetPrintSaveDataSub(int row, int no, int savePoint, int hour, int minute, int second, s8 level, u16 room, u16 clearNum) {
    int stage = room >> 8;
    int roomNo = room & 0xFF;
    f32 scale[3] = { 0.75f, 0.75f, 0.75f };
    f32 scaleUS[3] = { 1.1f, 1.0f, 1.1f };
    SetIdDisp((eMcIdMarkNo)(row + MARK_ROW_NO), true);
    SetIdNumber((eMcIdMarkNo)(row + MARK_ROW_NO), no + 1);
    if (savePoint == SAVE_POINT_NONE) {
        SetIdDisp((eMcIdMarkNo)(row + MARK_ROW), false);
        SetIdDisp((eMcIdMarkNo)(row + MARK_ROW_NO_DATA), true);
        SetIdMess((eMcIdMarkNo)(row + MARK_ROW_NO_DATA), 0x2006);
        SetIdColor((eMcIdMarkNo)(row + MARK_ROW_NO), 0x801E1C1E);
        return;
    }
    SetIdDisp((eMcIdMarkNo)(row + MARK_ROW), true);
    SetIdDisp((eMcIdMarkNo)(row + MARK_ROW_NO_DATA), false);
    SetIdColor((eMcIdMarkNo)(row + MARK_ROW_NO), 0x80808080);
    u32 mess;
    if (stage) {
        mess = (stage - 1) * 16 + (roomNo + 0x2023);
    } else {
        mess = 0x20A3;
    }
    if (mess >= 0x20A4) {
        mess = 0x20A3;
    }
    SetIdMess((eMcIdMarkNo)(row + MARK_ROW_PLACE), mess);
    SetIdScale((eMcIdMarkNo)(row + MARK_ROW_PLACE), 0.75f, 0.75f);
    SetIdNumber((eMcIdMarkNo)(row + MARK_ROW_HOUR), hour);
    SetIdNumber((eMcIdMarkNo)(row + MARK_ROW_MINUTE), minute);
    SetIdNumber((eMcIdMarkNo)(row + MARK_ROW_SECOND), second);
    f32 *pScale = Sys.m_Language == cSys::LANGUAGE_US ? scaleUS : scale;
    SetIdMess((eMcIdMarkNo)(row + MARK_ROW_LEVEL), level + 0x2000);
    SetIdScale((eMcIdMarkNo)(row + MARK_ROW_LEVEL), pScale[level], 1.0f);
    if (clearNum) {
        SetIdNumber((eMcIdMarkNo)(row + MARK_ROW_CLEAR_NUM), clearNum);
        SetIdMess((eMcIdMarkNo)(row + MARK_ROW_CLEAR), 0x20A6);
    } else {
        SetIdDisp((eMcIdMarkNo)(row + MARK_ROW_CLEAR_NUM), false);
        SetIdMess((eMcIdMarkNo)(row + MARK_ROW_CLEAR), 0x2005);
    }
}
