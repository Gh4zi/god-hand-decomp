#include "include_asm.h"
#include "bit.h"
#include "cCamManager.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCollisionSolidManage.h"
#include "cCollisionUnit.h"
#include "cDamageUnit.h"
#include "cDataManager.h"
#include "cDoor.h"
#include "cEmManage.h"
#include "cEvent.h"
#include "cMessage.h"
#include "cObj.h"
#include "cObjPtrArrayWrapper.h"
#include "cRoomSave.h"
#include "cScenario.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "cSubScr.h"
#include "cWorldTime.h"
#include "eekernel.h"
#include "HideModelMgr.h"
#include "moji.h"
#include "Sys.h"
#include "worldLight.h"

/* how long the parts of Move took, with the sign changed. GUESS: the names */
extern int FrameTime;
extern int ObjTime;
extern int CollisionTime;
extern int MoveTime;

void MoveObj();
void MoveEffect();

/* everything in the game moves by one frame */
void Move() {
    MoveTime = FrameTime;
    CollisionTime = *T1_COUNT;
    g_CollisionManager.move();
    CollisionTime -= *T1_COUNT;
    CollScr().move();
    WorldTime.move();
    Event.move();
    Sce()->moveBegin();
    CamManager.moveMotCamera();
    EmManage().Main();
    World_light_work.Move();
    g_DmgManage.move();
    MoveObj();
    g_CollSolidManage.Move();
    SaveLoad->move();
    getSubScr()->move();
    MoveEffect();
    Door.move();
    Sce()->move();
    CamManager.move();
    if (!bitCk(Sys.m_StopFlag, 17)) {
        scrMoveArray.turnToCamera();
    }
    HideModelMgr::g_Singleton.move();
    getMessage()->move();
    getCockpit()->move();
    g_DataManager.move();
    g_EmdManager.move();
    Snd.Move();
    MoveTime -= *T1_COUNT;
}

void MoveObj() {
    ObjTime = *T1_COUNT;
    if (!bitCk(Sys.m_StopFlag, 27)) {
        scrArray.m_SpeedRate = 1.0f;
    }
    if (!bitCk(Sys.m_StopFlag, 17)) {
        cObj **ppObj = objArray.begin();
        cObj **ppEnd = objArray.end();
        while (ppObj != ppEnd) {
            cObj *&pObj = *ppObj++;
            if (!isFlag(pObj->m_ModelFlag, cObj::MODEL_SUSPEND) && !(pObj->m_ModelFlag & cObj::MODEL_RELEASED)) {
                pObj->Move();
                pObj->field_0x2f0 &= 0xFFFFFFFC; /* not CLOTH_RESET, not CLOTH_FOLLOW */
            }
        }
    }
    if (!bitCk(Sys.m_StopFlag, 27)) {
        scrArray.move();
    }
    ObjTime -= *T1_COUNT;
    printf(100, 124, 0, 4, "obj     %d", objArray.size());
}

INCLUDE_DATA
