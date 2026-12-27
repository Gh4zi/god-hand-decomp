#include "HideModelMgr.h"
#include "bit.h"
#include "cCamManager.h"
#include "cCamera.h"
#include "cCollisionScroll.h"
#include "cObjBaseArray.h"
#include "cOmBase.h"
#include "cPlBase.h"
#include "cScrArray.h"
#include "include_asm.h"
#include "mesh.h"
#include "objId.h"
#include "Quaternion.h"
#include "Sys.h"
#include "vec.h"

HideModelMgr HideModelMgr::g_Singleton;

/* GUESS: the names of these three */
static inline bool isGameObj(const cObj *pObj) {
    int id = pObj->m_Id;
    return isIdInRange(id, OBJ_ID_PL, OBJ_ID_EM - 1) || isIdInRange(id, OBJ_ID_EM, OBJ_ID_OM) || isIdInRange(id, OBJ_ID_OM, OBJ_ID_EF) ||
           isIdInRange(id, OBJ_ID_EF, OBJ_ID_EF + 0x100);
}

static inline void hideModel(cObj *pObj) {
    for (MESH *pMesh = pObj->getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        pMesh->m_Flag |= 1;
    }
}

static inline void showModel(cObj *pObj) {
    for (MESH *pMesh = pObj->getMeshPtr(0); pMesh; pMesh = pMesh->m_pNext) {
        pMesh->m_Flag &= ~1;
    }
}

void HideModelMgr::roomInit() {
    AKG_HEADER *pData = g_CollScr.m_pData;
    if (pData) {
        for (int i = 0; i < pData->m_HideModelNum; i++) {
            AKG_HIDE_MODEL *pModel = g_CollScr.getHideModel(i);
            if (pModel && pModel->m_NameLow) {
                cObj *pObj = scrArray.SearchScroll(pModel->m_Name);
                if (pObj) {
                    pModel->m_pObj = pObj;
                    pModel->m_NameLow = 0;
                }
            }
        }
    }
    ClearHiddenModelList();
}

INCLUDE_ASM(move__12HideModelMgr);

bool HideModelMgr::add(cObj *pObj) {
    for (int i = 0; i < MODEL_MAX; i++) {
        if (m_pModel[i] == pObj) {
            return true;
        }
        if (!m_pModel[i]) {
            m_pModel[i] = pObj;
            return true;
        }
    }
    return false;
}

void HideModelMgr::ResetHiddenModels() {
    for (cObj **ppObj = scrArray.begin(); ppObj < scrArray.end(); ppObj++) {
        showModel(*ppObj);
    }
    for (cObjBase **ppObj = objbaseArray.begin(); ppObj < objbaseArray.end(); ppObj++) {
        if (isGameObj(*ppObj)) {
            cGameObj *pObj = (cGameObj *)*ppObj;
            bitOff(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_1);
        }
    }
}

void HideModelMgr::showListed() {
    for (int i = 0; i < MODEL_MAX; i++) {
        if (m_pModel[i]) {
            showModel(m_pModel[i]);
        }
    }
    for (cObjBase **ppObj = objbaseArray.begin(); ppObj < objbaseArray.end(); ppObj++) {
        if (isGameObj(*ppObj)) {
            cGameObj *pObj = (cGameObj *)*ppObj;
            bitOff(pObj->m_GameObjFlag, cGameObj::GAMEOBJ_CLIP_1);
        }
    }
}

void HideModelMgr::ClearHiddenModelList() {
    for (int i = 0; i < MODEL_MAX; i++) {
        m_pModel[i] = 0;
    }
}

bool HideModelMgr::isHidden(cObj *pObj) {
    for (int i = 0; i < MODEL_MAX; i++) {
        if (!m_pModel[i]) {
            return false;
        }
        if (m_pModel[i] == pObj) {
            return true;
        }
    }
    return false;
}

bool HideModelMgr::isHitHidden(const cVec &from, const cVec &to) {
    AK_HIT_INFO *pInfo[8];
    u32 infoNum;
    if (g_CollScr.checkLine(from, to, 0, 0, 7, 300, pInfo, 8, &infoNum, 0, 0, 0, false)) {
        for (u32 i = 0; i < infoNum; i++) {
            AKG_HIDE_MODEL *pModel = g_CollScr.getHideModel(pInfo[i]->m_HideNo);
            if (pInfo[i]->m_HideScrNum == 0) {
                return true;
            }
            for (int j = 0; j < pInfo[i]->m_HideScrNum; j++) {
                if (pModel[j].m_NameLow == 0 && pModel[j].m_pObj && !isHidden(pModel[j].m_pObj)) {
                    return true;
                }
            }
        }
    }
    return false;
}
