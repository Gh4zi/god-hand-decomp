/* 49.12%, 109 of 114 instructions. Stuck: what the loop pass takes out. The game has 1, Sys, "JMP", 0.01f and DEG_TO_RAD in front of the loop (20 stays in it) and so keeps angY on the stack;
   ours moves only "JMP" and 0.01f: tools/loops.py gives 78 instructions in the loop, each of these constants with life 1.
   Sure: the test of the room ends the loop (`break`), the two tests of the file return 0.
   Excluded: while / while (1), the constant first in the product and the comparison, inline functions for the kind, for the file and for the point.
   Next: a loop inside a loop or `do { } while (0)` (what was moved once is moved again), a loop with fewer instructions. */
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
            *angY = point->m_AngY * DEG_TO_RAD;
            return 1;
        }
        break;
    }
    return 0;
}
