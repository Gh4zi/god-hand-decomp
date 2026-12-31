/* 93.8%, 208 of 210 instructions. The number of the next point: in the game the point that was just loaded for the test of ONE_WAY stays in $a0
   and is copied to the result in $a3 (bne; b; daddu $a3, $a0); here both are one register and the copy is gone.
   With the two flag tests turned round (`(int)line->m_Flag < 0 && !(line->m_Flag & PATH_LINE::ENABLE)`) it is 97.14%, 210 of 210: that copy is right then, and only the order of these two
   tests is wrong (the game asks ENABLE first), with isFound loaded into $v0 in place of $a0 at the end. So the cause is in the first test, not in getOther().
   Excluded: getOther() with one, two or three returns, with a local result, by reference, as u16, s16, u32, with ? :, as a loop; inline functions (bool, int) for each of the two tests, nested ifs.
   Next: another form of the first test that asks ENABLE first and still leaves one comparison more than now. */
f32 PathFinding::search(int *pPointNo, u32 max, int start, int goal, int depth) {
    f32 result = 0.0f;
    bool isFound = false;
    int route[depth];
    int lineNo[depth];
    bool isUsed[m_PointNum];
    f32 length[m_PointNum];

    if (start == goal) {
        if (max > 0) {
            pPointNo[0] = goal;
        }
        if (max > 1) {
            pPointNo[1] = NO_POINT;
        }
        return result;
    }
    for (int i = 0; i < m_PointNum; i++) {
        isUsed[i] = false;
        length[i] = 3.402823466e38f;
    }
    route[0] = start;
    lineNo[0] = -1;
    u32 num = 1;
    result = 0.0f;
    f32 len = result;
    while (1) {
        int no = route[num - 1];
        PATH_POINT *point = &m_pPoint[no];
        isUsed[no] = true;
        length[no] = len;
        lineNo[num - 1]++;
        if (no == goal || lineNo[num - 1] >= point->m_LineNum) {
            if (no == goal) {
                isFound = true;
                memcpy(pPointNo, route, min(num + 1, max) * sizeof(int));
                result = len;
            }
            isUsed[no] = false;
            route[num] = NO_POINT;
            num--;
            if (num == 0) {
                break;
            }
            len = length[route[num - 1]];
        } else {
            PATH_LINE *line = &m_pLine[point->m_pLineNo[lineNo[num - 1]]];
            if (!(line->m_Flag & PATH_LINE::ENABLE) && (int)line->m_Flag < 0) {
                continue;
            }
            if ((line->m_Flag & PATH_LINE::ONE_WAY) && line->m_PointNo[1] == no) {
                continue;
            }
            int next = line->getOther(no);
            if (isUsed[next] == true) {
                continue;
            }
            f32 nextLen = len + line->m_Length;
            if (length[next] < nextLen) {
                continue;
            }
            if (num < depth - 1) {
                route[num] = next;
                route[num + 1] = NO_POINT;
                lineNo[num] = -1;
                len = nextLen;
                num++;
            }
        }
    }
    if (!isFound) {
        result = 3.402823466e38f;
    }
    return result;
}
