#include <new>
#include "cSubScrWaza.h"
#include "include_asm.h"
#include "bit.h"
#include "cCamManager.h"
#include "cCoreSave.h"
#include "cIDManager.h"
#include "cSkillListManager.h"
#include "Sys.h"
#include "worldLight.h"

enum {
    MESS_KIND = 0x30C6
};

void cSubScrWaza::init() {
    cSubScrBase::init();
    m_pPl = 0;
}

void cSubScrWaza::open() {
    u16 i = 0;
    cSubScrBase::open();
    if (load("idsubscrwaza")) {
        IDSys->pManager->setIDData((eIdData)ID_DATA_WAZA, (u32 *)m_pData);
        m_IdBase.initialize((eIdData)ID_DATA_WAZA, ID_NO_NONE);
        m_IdBase.resetAnim();
        m_ListId.initialize((eIdData)ID_DATA_WAZA, (eIdNo)1);
        m_ListId.resetAnim();
        m_PowerId.initialize((eIdData)ID_DATA_WAZA, (eIdNo)2);
        m_PowerId.resetAnim();
        m_Cursor = 0;
        m_NextId = SUB_SCR_WAZA;
        m_Cursor2 = 0;
        m_Cursor3 = 0;
        m_Unknown5D = 0;
    }
    for (i = 0; i < WORK_NUM; i++) {
        m_pWork[i] = m_IdBase.getIDWork(i);
    }
    for (i = 0; i < LIST_NUM; i++) {
        m_pListWork[i] = m_ListId.getIDWork(i);
    }
    m_IdBase.restartAnim();
    m_ListId.restartAnim();
    SkillListManager.SetData();
    m_pListWork[21]->m_MessageNo = 0x30F9;
    m_Select = 0;
    m_ComboST = CoreSave.getComboST();
    m_pPl = (pl00 *)Getplayer();
    CamManager.setSubScrCamera(0);
    m_pCam = &CamManager.m_SubScrCamera;
    m_PlPos = m_pPl->m_Rot;
    m_pPl->m_Rot = cVec(0.0f, 0.0f, 0.0f);
    cVec pos(*m_pPl->m_pPos);
    m_pCam->m_Target = pos + cVec(-1.74894f, 0.75f, 0.1001f);
    m_pCam->m_Pos = m_pCam->m_Target + cVec(2.49258f, 0.35f, 6.215f);
    World_light_work.setSubScrLight();
    bitOnTop(&Sys.m_StopFlag2, 5);
    bitOnTop(&Sys.m_StopFlag2, 6);
    bitOnTop(&Sys.m_StopFlag2, 1);
    bitOnTop(&Sys.m_StopFlag2, 2);
    bitOnTop(&Sys.m_StopFlag2, 3);
    bitOnTop(&Sys.m_StopFlag2, 4);
    bitOffTop(&Sys.m_StopFlag2, 10);
    bitOffTop(Sys.m_StopFlag, 0);
    bitOffTop(&Sys.m_StopFlag2, 0);
    m_pPl->m_OtType = 6;
    m_SkillNo = PL_SKILL_NONE;
    m_Answer = 0;
    for (i = 0; i < POWER_NUM; i++) {
        m_PowerTime[i] = 0;
        m_Power[i] = 0;
    }
    m_PowerNo = 0;
}

void cSubScrWaza::close() {
    cSubScrBase::close();
    CamManager.setOldCamera(0);
    m_pPl->m_Rot = m_PlPos;
    m_pPl->m_OtType = 10;
    m_pPl->SubscreenMode(0);
    m_PowerId.release();
    m_ListId.release();
    m_IdBase.release();
    IDSys->pManager->releaseIDData((eIdData)ID_DATA_WAZA);
    release();
    World_light_work.resetSubScrLight();
}

INCLUDE_ASM(move__11cSubScrWaza);

INCLUDE_ASM(trans__11cSubScrWaza);

INCLUDE_ASM(control__11cSubScrWaza);

void cSubScrWaza::setNext() {
    switch (m_Mode) {
    case 0:
        m_NextId = SUB_SCR_NONE;
        break;
    case 1:
        m_NextId = SUB_SCR_BACK;
        break;
    }
}

void cSubScrWaza::setSkillKind(u16 skill) {
    u8 num = 0;
    SKILL_DATA *pData = SkillListManager.GetData(skill);
    if (!pData) {
        return;
    }
    if (pData->m_Flag & SKILL_DATA::FLAG_KIND_2) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 1;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][1];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_3) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 2;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][2];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_4) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 3;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][3];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_5) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 4;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][4];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_6) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 5;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][5];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_7) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 6;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][6];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_8) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 7;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][7];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_9) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 8;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][8];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_10) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 9;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][9];
        m_pWork[WORK_KIND_BACK + num]->show();
        num++;
    }
    if ((pData->m_Flag & SKILL_DATA::FLAG_KIND_1) && num < KIND_NUM) {
        m_pWork[WORK_KIND + num]->m_MessageNo = MESS_KIND + 0;
        m_pWork[WORK_KIND + num]->m_ScaleX = SubScrItemScale[Sys.m_Language][0];
        m_pWork[WORK_KIND_BACK + num]->show();
    }
}
