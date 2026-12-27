/* 58%, the whole flow written, not worked on after the first comparison. The cases of the last switch have to be put into the order of the game (draft.py), g_EmManage needs $s0. */
void SetActionCatch(cEm00 *pEm) {
    cPlBase *pl = Getplayer();
    if (g_EmManage.CkPlCatched()) {
        return;
    }
    if (IS_ACT_ENABLE(pl)) {
        f32 range;
        switch (pEm->field_0x564) {
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
            range = 25.0f;
            if (pEm->field_0x620) {
                range = 49.0f;
            }
            break;
        case OBJ_ID_EM6A:
            range = 100.0f;
            if (pEm->field_0x620) {
                range = 144.0f;
            }
            break;
        default:
            range = 4.0f;
            if (pEm->field_0x620) {
                range = 9.0f;
            }
            break;
        }
        if (capVu0MagnitudeSqXZ(*pEm->getPos(), *pl->m_pPos) > range) {
            return;
        }
        f32 height = pl->m_pPos->y - pEm->getPos()->y;
        height = absV(height);
        if (height > 0.5f) {
            return;
        }
        f32 diff = Turn_dest(*pl->m_pPos, pl->m_Rot.y, *pEm->getPos(), PI);
        diff = absV(diff);
        if (diff > PI / 4.0f) {
            return;
        }
        cVec from;
        cVec to;
        switch (pEm->field_0x564) {
        case OBJ_ID_EM60:
        case OBJ_ID_EM64:
        case OBJ_ID_EM65:
        case OBJ_ID_EM6A:
            break;
        default:
            from = *pl->m_pPos;
            to = *pEm->getPos();
            from.y += 0.5f;
            to.y += 0.5f;
            if (ChkLine(from, to, NULL, NULL, 7, 0, NULL, 0, NULL, NULL, 0, NULL, true)) {
                return;
            }
            break;
        }
        pEm->field_0x620 = 1;
        switch (pEm->field_0x564) {
        case OBJ_ID_EM05:
        case OBJ_ID_EM06:
        case OBJ_ID_EM07:
        case OBJ_ID_EM08:
        case OBJ_ID_EM24:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_22, ACT_BTN_TYPE_0, (void *)actCatched33, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM09:
        case OBJ_ID_EM13:
        case OBJ_ID_EM14:
        case OBJ_ID_EM15:
        case OBJ_ID_EM17:
        case OBJ_ID_EM1F:
        case OBJ_ID_EM20:
        case OBJ_ID_EM21:
        case OBJ_ID_EM22:
        case OBJ_ID_EM23:
        case OBJ_ID_EM41:
        case OBJ_ID_EM50:
        case OBJ_ID_EM51:
        case OBJ_ID_EM56:
        case OBJ_ID_EM75:
        case OBJ_ID_EM76:
        case OBJ_ID_EM7E:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_18, ACT_BTN_TYPE_0, (void *)actCatched28, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM0F:
        case OBJ_ID_EM10:
        case OBJ_ID_EM11:
        case OBJ_ID_EM26:
        case OBJ_ID_EM70:
        case OBJ_ID_EM71:
        case OBJ_ID_EM72:
        case OBJ_ID_EM73:
        case OBJ_ID_EM74:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_15, ACT_BTN_TYPE_0, (void *)actCatched30, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM0A:
        case OBJ_ID_EM0B:
        case OBJ_ID_EM0C:
        case OBJ_ID_EM0D:
        case OBJ_ID_EM0E:
        case OBJ_ID_EM45:
        case OBJ_ID_EM47:
        case OBJ_ID_EM4F:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_16, ACT_BTN_TYPE_0, (void *)actCatched31, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM46:
            if (pEm->field_0x621 == 1) {
                g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_18, ACT_BTN_TYPE_0, (void *)actCatched28, pEm, ACT_FUNC_CALL);
            } else {
                g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_38, ACT_BTN_TYPE_0, (void *)actCatched32, pEm, ACT_FUNC_CALL);
            }
            break;
        case OBJ_ID_EM18:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_18, ACT_BTN_TYPE_0, (void *)actCatched28, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM78:
        case OBJ_ID_EM79:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_38, ACT_BTN_TYPE_0, (void *)actCatched32, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM1A:
        case OBJ_ID_EM1B:
        case OBJ_ID_EM1C:
        case OBJ_ID_EM1D:
        case OBJ_ID_EM1E:
        case OBJ_ID_EM25:
        case OBJ_ID_EM2C:
        case OBJ_ID_EM2D:
        case OBJ_ID_EM2E:
        case OBJ_ID_EM2F:
        case OBJ_ID_EM48:
        case OBJ_ID_EM49:
        case OBJ_ID_EM4C:
        case OBJ_ID_EM4D:
        case OBJ_ID_EM4E:
        case OBJ_ID_EM52:
        case OBJ_ID_EM5A:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_26, ACT_BTN_TYPE_0, (void *)actCatched34, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM27:
        case OBJ_ID_EM28:
        case OBJ_ID_EM29:
        case OBJ_ID_EM2A:
        case OBJ_ID_EM2B:
        case OBJ_ID_EM3A:
        case OBJ_ID_EM43:
        case OBJ_ID_EM44:
        case OBJ_ID_EM4A:
        case OBJ_ID_EM4B:
        case OBJ_ID_EM5B:
            if (pEm->field_0x621 == 1) {
                g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_18, ACT_BTN_TYPE_0, (void *)actCatched28, pEm, ACT_FUNC_CALL);
            } else {
                g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_13, ACT_BTN_TYPE_0, (void *)actCatched29, pEm, ACT_FUNC_CALL);
            }
            break;
        case OBJ_ID_EM60:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_18, ACT_BTN_TYPE_0, (void *)actCatched35, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM64:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_18, ACT_BTN_TYPE_0, (void *)actCatched36, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM65:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_18, ACT_BTN_TYPE_0, (void *)actCatched37, pEm, ACT_FUNC_CALL);
            break;
        case OBJ_ID_EM6A:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_18, ACT_BTN_TYPE_0, (void *)actCatched38, pEm, ACT_FUNC_CALL);
            break;
        default:
            g_ActBtn.set(SCE_PRIORITY_10, ACT_TYPE_13, ACT_BTN_TYPE_0, (void *)actCatched29, pEm, ACT_FUNC_CALL);
            break;
        }
    }
}
