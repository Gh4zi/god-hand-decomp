/* 90.81%, 283 instructions as in the game, all the same operations: only three saved registers change places. pos ($s5, needs $s3), the copy of check and the pointer
   to list[i] ($s3, needs $s4), PATH_LINE::ENABLE and the pointer to dist[i] ($s4, needs $s5): pos has too little priority, one use more would do.
   Proven: ChkLine written out in all three arms, each with its own `list[i] = NULL; dist[i] = FLT_MAX;`; one variable `no` in all loops; ENABLE through isFlag, DISABLE tested directly.
   Without effect: ChkLine through an inline function, a reference to pos in the first loop. Next: tools/lreg.py and tools/permute.py. Needs FLT_MAX (3.4028235e+38f). */
/* The nearest line of the net of ways. check: nothing stands between it and pos. */
PATH_LINE *searchNearLine(const cVec &pos, int check) {
    PathFinding *path = Game.getPath();
    f32 dist[4] = {FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX};
    PATH_LINE *list[4];
    int no = 0;
    memset(list, 0, sizeof(list));
    for (int i = 0; i < path->m_LineNum; i++) {
        PATH_LINE *line = path->getLine(i);
        if (!isFlag(line->m_Flag, PATH_LINE::ENABLE) && (line->m_Flag & PATH_LINE::DISABLE)) {
            continue;
        }
        LenPosLineReslt result;
        f32 d = LengthPositionToGivenLine(pos, path->getPoint(line->m_PointNo[0])->m_Pos, path->getPoint(line->m_PointNo[1])->m_Pos, &result);
        if (d < dist[no]) {
            dist[no] = d;
            list[no] = line;
            no = 0;
            for (int j = 1; j < 4; j++) {
                if (dist[no] < dist[j]) {
                    no = j;
                }
            }
        }
    }
    if (check) {
        for (int i = 0; i < 4; i++) {
            if (list[i]) {
                PATH_POINT *start = path->getPoint(list[i]->m_PointNo[0]);
                PATH_POINT *end = path->getPoint(list[i]->m_PointNo[1]);
                LenPosLineReslt result;
                LengthPositionToGivenLine(pos, start->m_Pos, end->m_Pos, &result);
                if (result == LEN_POS_LINE_START) {
                    if (ChkLine(pos, start->m_Pos, NULL, NULL, 7, 0x60, NULL, 0, NULL, NULL, 0, NULL, true)) {
                        list[i] = NULL;
                        dist[i] = FLT_MAX;
                    }
                } else if (result == LEN_POS_LINE_END) {
                    if (ChkLine(pos, end->m_Pos, NULL, NULL, 7, 0x60, NULL, 0, NULL, NULL, 0, NULL, true)) {
                        list[i] = NULL;
                        dist[i] = FLT_MAX;
                    }
                } else {
                    cVec foot = getLineNormal(start->m_Pos, end->m_Pos, pos);
                    foot = getFootOnLine(start->m_Pos, end->m_Pos, pos, pos + foot);
                    if (ChkLine(pos, foot, NULL, NULL, 7, 0x60, NULL, 0, NULL, NULL, 0, NULL, true)) {
                        list[i] = NULL;
                        dist[i] = FLT_MAX;
                    }
                }
            }
        }
    }
    no = 0;
    for (int i = 1; i < 4; i++) {
        if (dist[i] < dist[no]) {
            no = i;
        }
    }
    return list[no];
}
