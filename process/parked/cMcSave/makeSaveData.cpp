/* 99.2%, one branch: the choice of the room number is bnel to the one of m_pReserve in the game, beql to the one of pJump in ours.
   Excluded: ?:, if / else both ways round, a value before the test, flagTest. Also excluded (31 December): the store in both arms, inline functions that give the bit, the reservation or the number of the room (96.8 to 99.2%). */
void cMcSave::makeSaveData() {
    const DOOR_JUMP *pJump;

    SaveManager()->setCheckPoint(true, 0, 0);
    if (Sys.m_RoomNo == 0 || Sys.m_RoomNo == 0x21) {
        pJump = Door.getCasinoJump();
    } else {
        pJump = Door.getJump();
    }
    SaveManager()->m_CheckPoint.m_Pos[0] = pJump->m_Pos[0];
    SaveManager()->m_CheckPoint.m_Pos[1] = pJump->m_Pos[1];
    SaveManager()->m_CheckPoint.m_Pos[2] = pJump->m_Pos[2];
    SaveManager()->m_CheckPoint.m_Ang[1] = pJump->m_AngY;
    SaveManager()->m_Core.m_RoomNo = pJump->m_RoomNo;
    SaveManager()->m_Core.field_0x0e = Sys.m_RoomNo;
    memset(m_pSave, 0, SAVE_SIZE);
    if (Mc.m_SavePoint == 1) {
        *(SAVE_BLOCK<CORE_SAVE> *)&m_pSave->m_Core = *(SAVE_BLOCK<CORE_SAVE> *)&SaveManager()->m_Core;
        *(SAVE_BLOCK<ROOM_SAVE_WORK> *)&m_pSave->m_Room = *(SAVE_BLOCK<ROOM_SAVE_WORK> *)&SaveManager()->m_Room;
        *(SAVE_BLOCK<CHECK_POINT> *)&m_pSave->m_CheckPoint = *(SAVE_BLOCK<CHECK_POINT> *)&SaveManager()->m_CheckPoint;
        m_pSave->m_Core.m_GlobalTime = 0;
        m_pSave->m_Core.m_StageTime = 0;
        m_pSave->m_Core.m_RoomNo = 0x100;

        cRoomJump jump;
        cVec pos;
        jump.setTblAddr(Sys.m_pRoomJumpTbl);
        jump.setNextPos(m_pSave->m_Core.m_RoomNo, 0, &pos);
        m_pSave->m_CheckPoint.m_Pos[0] = pos.x;
        m_pSave->m_CheckPoint.m_Pos[1] = pos.y;
        m_pSave->m_CheckPoint.m_Pos[2] = pos.z;
        m_pSave->m_CheckPoint.m_Ang[1] = pos.w;
    } else {
        *(SAVE_BLOCK<CORE_SAVE> *)&m_pSave->m_Core = *(SAVE_BLOCK<CORE_SAVE> *)&SaveManager()->m_Core;
        *(SAVE_BLOCK<ROOM_SAVE_WORK> *)&m_pSave->m_Room = *(SAVE_BLOCK<ROOM_SAVE_WORK> *)&SaveManager()->m_Room;
        *(SAVE_BLOCK<CHECK_POINT> *)&m_pSave->m_CheckPoint = *(SAVE_BLOCK<CHECK_POINT> *)&SaveManager()->m_CheckPoint;
    }
    SetOmakeFlag(m_pSave);
    m_pSave->m_Version = 0.1f;
    int point = Mc.m_SavePoint;
    m_pSave->m_SavePoint = point;
    m_pSave->m_GameLevel = m_pSave->m_Core.m_Difficulty;
    if (Mc.m_SavePoint == 1) {
        m_pSave->m_RoomNo = m_pSave->m_Core.m_RoomNo;
    } else {
        u16 room;
        if (Event.m_pReserve->m_Flag & (1 << EVENT_RESERVE::RESERVE_ON)) {
            room = Event.m_pReserve->m_RoomNo;
        } else {
            room = pJump->m_RoomNo;
        }
        m_pSave->m_RoomNo = room;
    }
    m_pSave->m_ClearNum = m_pSave->m_Core.m_ClearNum;
    if (!sceCdReadClock(&m_pSave->m_Clock) || m_pSave->m_Clock.stat) {
        ClockTimeInit();
        int no = GetNewFile();
        GH_SAVE_WORK *pSave = m_pSave;
        pSave->m_Clock = GetInfoDataAddr(no)->m_Clock;
        m_pSave->m_Clock.second++;
    }
    m_pSave->m_CheckSum = MakeCheckSum(m_pSave);
    makeIconSys();
}
