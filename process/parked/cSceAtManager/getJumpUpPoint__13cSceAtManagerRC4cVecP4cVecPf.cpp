/* MATCH with -mvu0-use-vf0-vf15 (process/leads/vu0_option.md), as it stands. Put it in as soon as the option is in config/compiler.json. */
int cSceAtManager::getJumpUpPoint(const cVec &pos, cVec *to, f32 *angY) {
    cSceAtUnit *unit = getTop();
    while ((unit = getNext(unit)) != 0) {
        if (unit->m_Id != SCE_AT_JUMP) {
            continue;
        }
        if (unit->m_Jump.m_Kind != cSceAtUnit::JUMP_KIND_UP) {
            continue;
        }
        cVec p(pos);
        cArea area;
        getWorldArea(area, unit);
        if (area.HitCheck(p) != 1) {
            continue;
        }
        SCE_JUMP_FILE *file = (SCE_JUMP_FILE *)SearchData(Sys.m_pRoomData, "JMP", 0);
        if (!file) {
            return 0;
        }
        if (unit->m_Jump.m_JumpNo >= file->m_Num) {
            return 0;
        }
        SCE_JUMP_POINT *point = &file->m_Point[unit->m_Jump.m_JumpNo];
        if (point->m_RoomNo == Sys.m_RoomNo) {
            to->set(point->m_Pos[0] * 0.01f, point->m_Pos[1] * 0.01f, point->m_Pos[2] * 0.01f);
            f32 rate = DEG_TO_RAD;
            *angY = point->m_AngY * rate;
            return 1;
        }
        break;
    }
    return 0;
}
