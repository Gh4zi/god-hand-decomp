/* One of the reloads: matches with the plain g_Sce when both rules of tools/late_loads.py are off (compiled again on 31 December 2026); waits for that decision. */
/* 99.32%, 147 instructions as the game. Only `lw $a0, g_Sce` stands in front of `li $a3, -1`, in the game behind it (ACT_FUNC_TASK).
   Proven: the loop is a do while whose test reads the next unit; g_Sce is the plain variable (Sce() moves its address out of the loop).
   Excluded: a local for the scenario, the function or -1, an inline function around the call, other casts, permute.py (4 minutes, twice). */
void cActionButton::move() {
    if (stopCk(cSys::NOSTOP2_ACT_BTN)) {
        hide();
        moveUnit();
        return;
    }
    if (bitCkTop(Sys.m_StopFlag, cSys::NOSTOP_ACT_BTN)) {
        return;
    }
    hide();
    cOtTag *tag = &m_Ot[SCE_PRIORITY_NUM - 1];
    if (tag) {
    cUnit *next;
    do {
        if (tag->m_Kind != cOtTag::KIND_UNIT) {
            continue;
        }
        cActionButtonUnit *unit = (cActionButtonUnit *)tag;
        if (unit->m_ActType == ACT_TYPE_NONE) {
            continue;
        }
        if (!unit->isActOk()) {
            continue;
        }
        switch (unit->m_FuncType) {
        case ACT_FUNC_CALL:
            show(unit);
            if (unit->isPush() == 1 && unit->m_pFunc) {
                ((void (*)(void *))unit->m_pFunc)(unit->m_pArg);
            }
            break;
        case ACT_FUNC_TASK:
            show(unit);
            if (unit->isPush() == 1 && unit->m_pFunc) {
                g_ps2.stopKey(&Sys.m_Key);
                Sys.m_Pad[0].m_Push = 0;
                g_Sce->taskExec(*(void (*)(void *))unit->m_pFunc, unit->m_pArg, -1);
            }
            break;
        case ACT_FUNC_SCE_AT:
            show(unit);
            if (unit->isPush() == 1 && unit->m_pFunc) {
                g_ps2.stopKey(&Sys.m_Key);
                Sys.m_Pad[0].m_Push = 0;
                cSceAtUnit *at = (cSceAtUnit *)unit->m_pArg;
                bitOnTop(&at->m_HitFlag, cSceAtUnit::HIT_BIT_EXEC);
                ((void (*)(void *))unit->m_pFunc)(unit->m_pArg);
                if (at->m_TrgType & 0x80) {
                    g_SceAt.SetDisable(at->m_No);
                }
            }
            break;
        case ACT_FUNC_COMMAND:
            unit->moveReel();
            break;
        }
        break;
    } while (next = tag->m_pNext, tag = (cOtTag *)next, next);
    }
    moveUnit();
}
