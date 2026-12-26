/* the loop compares the number with 0xFFFFFFFF (u32); 81% with an int counter */
int createEmitters(u32 num, EST_DATA *pEst, cObj *pObj, cObj *pOwner, tagEFF_PARAM *pParam, int type, int ownerId, u16 effId) {
    for (; num--; pEst++) {
        if (!pParam) {
            if (pEst->m_Group) {
                continue;
            }
        } else if (pParam->m_Group != pEst->m_Group) {
            continue;
        }
        cObj *pTarget = pObj;
        if (pParam && (pParam->m_Flag & tagEFF_PARAM::FLAG_EVENT_OBJ)) {
            pTarget = getEventObjPtr(pEst->m_EventObjId);
        }
        if (pTarget == 0 && pEst->m_PartsNo != -1 && pEst->m_PartsNo != -4) {
            return 0;
        }
        espEmitter *pEmitter = PullEmitter(pEst->m_EmitterId);
        if (pEmitter == 0) {
            return 0;
        }
        if (!pEmitter->init(pEst, pTarget, pOwner, pParam, type, ownerId, effId) || !pEmitter->setup()) {
            PushEmitter(pEmitter);
            return 0;
        }
    }
    return 1;
}
