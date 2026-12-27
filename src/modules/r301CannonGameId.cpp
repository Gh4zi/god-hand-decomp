#include <new>

#include "bit.h"
#include "cCamera.h"
#include "cDvd.h"
#include "cIDManager.h"
#include "cSnd.h"
#include "include_asm.h"
#include "memory.h"
#include "r301CannonGameId.h"
#include "types.h"

r301CannonGameId::r301CannonGameId() : m_Flag(0) {
}

r301CannonGameId::~r301CannonGameId() {
}

int r301CannonGameId::Initialize() {
    char path[64];
    u32 *pData;

    IDManager->getLocalFileName(path, "idst3cannon", -1);
    eDvdId id = Dvd.ReadAlloc(path, (void **)&pData, RoomHeap, DVD_ID_NONE, 0, 0, 0);
    if (!id) {
        return 0;
    }
    Dvd.CheckWait(id);
    IDSys->pManager->setIDData((eIdData)ID_DATA_CANNON, pData);
    m_Id.initialize((eIdData)ID_DATA_CANNON, (eIdNo)0);
    m_Id.restartAnim();
    for (int i = 0; i < ID_NUM; i++) {
        m_Work[i].Initialize(m_Id.getIDWork(i));
    }
    m_Work[ID_HELP].SetMessNo(MESS_HELP);
    IDDisp(ID_NUM, false);
    m_Step = STEP_3;
    return 1;
}

void r301CannonGameId::Release() {
    m_Id.release();
    IDSys->pManager->releaseIDData((eIdData)ID_DATA_CANNON);
}

void r301CannonGameId::Move() {
    ExecCountDownAnim();
    for (int i = 0; i < ID_NUM; i++) {
        m_Work[i].Main();
    }
    m_Id.move();
}

void r301CannonGameId::Trans() {
    m_Id.trans();
}

void r301CannonGameId::IDDisp(eId no, bool isDisp) {
    if (no == ID_NUM) {
        for (int i = 0; i < ID_NUM; i++) {
            m_Work[i].SetDisp(isDisp);
        }
    } else {
        m_Work[no].SetDisp(isDisp);
    }
}

void r301CannonGameId::SetCountDownAnim(bool isStart) {
    if (isStart) {
        m_Step = STEP_3;
        bitOn(m_Flag, BIT_COUNT_DOWN);
    } else {
        m_Work[ID_GO].SetDisp(false);
        m_Work[ID_1].SetDisp(false);
        m_Work[ID_2].SetDisp(false);
        m_Work[ID_3].SetDisp(false);
        bitOff(m_Flag, BIT_COUNT_DOWN);
    }
}

INCLUDE_ASM(ExecCountDownAnim__16r301CannonGameId);

void r301CannonGameId::ExplanationDisp(bool isDisp) {
    m_Work[ID_HELP_BACK].SetDisp(isDisp);
    m_Work[ID_HELP].SetDisp(isDisp);
}
