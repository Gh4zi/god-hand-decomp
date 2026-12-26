/* 59%, 104 instructions for 108. Text of the loop is that of MoveEsp, which matches.
   Open: isObjMoving. The game has `a0 = 1` (the 1 in $s3 for the whole loop), then `movn $a0, $zero, $v0` of the flag; ours becomes sltiu.
   With it the 0x80000000 of bitCkTop goes out of the loop into $s4 as well (one more saved register, frame 0xA0).
   Excluded: ?:, isFlagClear, isSuspend(), value first and `if` behind it. Next: an inline function of cObj with two returns. */
void TransEsp() {
    bool isStop = bitCkTop(Sys.m_Flag5e4, 15);
    if (stopCk(3) || bitCkTop(Sys.m_Flag58c, 21)) {
        return;
    }
    for (int i = 0; i < ESP_NUM; i++) {
        if (bitCkTop(g_EspUsed, i) && !bitCkTop(g_EspKill, i) && !bitCkTop(g_EspKillOld, i)) {
            espBase *pEsp = getEsp(i);
            if (pEsp->m_pObj && (pEsp->m_pObj->m_ModelFlag & cObj::MODEL_SUSPEND)) {
                continue;
            }
            bool isObjMoving = false;
            if (pEsp->m_pObj) {
                isObjMoving = true;
                if (pEsp->m_pObj->m_ModelFlag & cObj::MODEL_SUSPEND) {
                    isObjMoving = false;
                }
            }
            if (isStop && !(pEsp->m_ParamFlag & tagEFF_PARAM::FLAG_EVENT)) {
                if (!getBit(pEsp->m_ParamFlag, 6)) {
                    if (!isObjMoving) {
                        continue;
                    }
                } else if (!bitCkTop(Sys.m_Flag5e4, 5)) {
                    continue;
                }
            }
            pEsp->Trans();
        }
    }
}
