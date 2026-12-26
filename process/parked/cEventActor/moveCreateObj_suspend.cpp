// moveCreateObj 95.0: only two registers are exchanged: the number of the figure sits in $s1, needs $s0, that of its model the other way round.
//   Excluded: a variable of their own for the number in the loop over the packs (72), the number of the model set after the first call (99.1, but movz in place of movn),
//   one variable for costumeId and baseId (93.8), other types. "goto ok" is what the game's branches show; do { } while (0) and an inline function move the blocks.
//   Next idea: a variable that several blocks share (that solved getCostumeModelId, ExtraRelease and ExtraInitialize of this file).
// suspendUnneededObj, unsuspendAllObj 58.7: every instruction is there, three registers go round: the object in $a2, needs $a0; the place in the list in $a0, needs $a1;
//   the result of isIdOutside in $a1, needs $a2. Needed: min of isIdOutside is a reference (0x300 stays in a register), *p is read again after the call of it.
//   95.8 with "(*p)->getId() == 0x376 || isIdOutside((*p)->getId(), ..)": right registers, but the number is loaded a second time.
/* GUESS: the name */
static inline bool isIdOutside(int id, const int &min, int max) {
    bool isMin = id >= min;
    return !(isMin && id < max);
}

void cEventActor::suspendUnneededObj() {
    if (EventEnv.isNoCamera()) {
        return;
    }
    for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
        if ((*p)->m_Id == 0) {
            continue;
        }
        int id = (*p)->getId();
        if (id == 0x376 || isIdOutside(id, OBJ_ID_OM, OBJ_ID_EF)) {
            (*p)->m_ModelFlag |= cObj::MODEL_SUSPEND;
        }
    }
}

void cEventActor::unsuspendAllObj() {
    if (EventEnv.isNoCamera()) {
        return;
    }
    for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
        if ((*p)->m_Id == 0) {
            continue;
        }
        int id = (*p)->getId();
        if (id == 0x376 || isIdOutside(id, OBJ_ID_OM, OBJ_ID_EF)) {
            (*p)->m_ModelFlag &= ~cObj::MODEL_SUSPEND;
        }
    }
}

static inline void setObjPos(cObjBase *pObj, cVec pos) {
    *pObj->m_pPos = pos;
    pObj->m_PosOld = *pObj->m_pPos;
}

static inline void setObjRot(cObjBase *pObj, const cVec &rot) {
    pObj->m_Rot = rot;
    pObj->m_Rot.x = Adjust_theta(pObj->m_Rot.x);
    pObj->m_Rot.y = Adjust_theta(pObj->m_Rot.y);
    pObj->m_Rot.z = Adjust_theta(pObj->m_Rot.z);
}

void cEventActor::moveCreateObj() {
    cVec zero;
    zero.set(0.0f, 0.0f, 0.0f);

    for (int i = 0; i < m_WorkNum; i++) {
        cEventActorInfo *pInfo = &m_pInfo[i];
        cEventActorWork *pWork = &m_pWork[i];
        bool isPack = false;
        int packNo = -1;
        int id = g_Sce->getObjIdFromStr(pInfo->m_Name);

        u8 objNo = pInfo->m_ObjNo;
        m_CrntCreateObjNo = objNo;
        pWork->m_Id = id;
        pWork->m_ObjNo = objNo;
        int modelId = id;
        int costumeId = getCostumeModelId(id);
        if (costumeId != OBJ_ID_NONE) {
            modelId = costumeId;
        }
        int baseId = getBaseEmId(id);
        if (baseId != OBJ_ID_NONE) {
            id = baseId;
        }
        if (isPackEm(modelId)) {
            cDataHolder *pHolder = g_EmdManager.m_pHolder;
            for (int j = 0; j < g_EmdManager.m_Num; j++) {
                modelId = pHolder[j].m_Id;
                if (modelId == OBJ_ID_NONE) {
                    continue;
                }
                packNo = GetEm00CharIndex((eObjId)modelId, (eObjId)id);
                if (packNo != -1) {
                    isPack = true;
                    break;
                }
            }
            if (packNo == -1) {
                m_Flag |= FLAG_ERROR;
                pWork->m_pObj = 0;
                continue;
            }
        }
        pWork->m_ModelId = modelId;
        if (!isPack && !g_DataManager.seeDataAddress((eObjId)id)) {
            pWork->m_Flag |= cEventActorWork::FLAG_DATA;
        }
        if (id == 0x500) {
            pWork->m_pObj = (cObjSimple *)searchObj((eObjId)0x500);
            if (pWork->m_pObj) {
                continue;
            }
        }
        pWork->m_Flag |= cEventActorWork::FLAG_CREATED;
        cObjSimple *pObj = (cObjSimple *)CreateEventObj((eObjId)modelId, OBJ_ID_NONE);
        if (isPack) {
            pObj->SetPackIndex(packNo);
        }
        if (pObj) {
            if (pObj->Initialize()) {
                setObjPos(pObj, zero);
                setObjRot(pObj, zero);
                pObj->m_Scale.x = pObj->m_Scale.y = pObj->m_Scale.z = 1.0f;
                pObj->R0_Init();
                pObj->calcParts();
goto ok;} else { delObj(pObj);}} else {pWork->m_Flag &= ~cEventActorWork::FLAG_DATA;}
m_Flag |= FLAG_ERROR;pObj = 0;ok:;pWork->m_pObj = pObj;        if (pObj) {
            pObj->m_pHeap = &RoomHeap;
            pWork->m_pObj->m_ModelFlag |= cObj::MODEL_SUSPEND;
            pWork->m_pObj->field_0x2f0 |= 0x1000;
            if (!ExtraInitialize((eObjId)pWork->m_Id, i)) {
                delObj(pWork->m_pObj);
                pWork->m_pObj = 0;
                m_Flag |= FLAG_ERROR;
            }
        }
    }

    cObjBase *pJacket = GetJacket();
    if (pJacket && !(pJacket->m_ModelFlag & cObj::MODEL_SUSPEND)) {
        for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
            cObj *pObj = *p;
            if (pObj->m_Id == OBJ_ID_PL01) {
                objArray.erase(p);
                objArray.insert(objArray.end(), pObj);
                break;
            }
        }
    }
    cObjBase *pPaper = ((pl00 *)Getplayer())->m_pPaper;
    if (pPaper && !(pPaper->m_ModelFlag & cObj::MODEL_SUSPEND)) {
        for (cObj **p = objArray.begin(); p != objArray.end(); p++) {
            cObj *pObj = *p;
            if (pObj->m_Id == 0x376) {
                objArray.erase(p);
                objArray.insert(objArray.end(), pObj);
                break;
            }
        }
    }
    m_Flag |= FLAG_END_CREATE;
}
