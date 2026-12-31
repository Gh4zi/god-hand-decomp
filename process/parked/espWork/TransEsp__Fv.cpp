/* MATCH with the option -mvu0-use-vf0-vf15 (31 December 2026), without it the constants stay in the loop: ready to land as soon as the option is in the build.
   Found: `bool x = false; if (p && !(flag & BIT)) { x = true; }` gives `li 1; movn`, every form that sets it to false behind true gives sltiu. */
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
            if (pEsp->m_pObj && !(pEsp->m_pObj->m_ModelFlag & cObj::MODEL_SUSPEND)) {
                isObjMoving = true;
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
