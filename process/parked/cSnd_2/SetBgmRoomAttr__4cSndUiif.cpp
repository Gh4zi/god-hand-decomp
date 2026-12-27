/* 90%: the choice is made in $v0 with movn and then copied to the place of attr ($s1), ours is a movz in $s1. Excluded: a new variable for it (71%). Next: an inline function that gives the attribute, `if (attr == 0)`. */
void cSnd::SetBgmRoomAttr(u32 attr, int no, f32 time) {
    int num;

    if (!m_pBgmTbl) {
        return;
    }
    attr = attr ? attr : 0x80000000;
    BGM_ROOM_ATTR *room = GetBgmRoomAttr(no >> 8, &num);
    if (!room) {
        return;
    }
    SetBgmOutTime(time);
    for (int i = 0; i < num; i++, room++) {
        if (room->m_RoomNo == no) {
            room->m_Attr = attr;
            if (no == Sys.m_RoomNo) {
                m_BgmDefAttr = attr;
            }
            return;
        }
    }
}
