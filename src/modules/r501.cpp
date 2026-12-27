#include <new>
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cIDBase.h"
#include "cOmBase.h"
#include "cPlBase.h"
#include "include_asm.h"
#include "objId.h"
#include "pl00.h"
#include "setScrollFlagScrollLayer.h"
#include "stageData.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* The room is the deck of a ship. A lever starts a game with a cannon: the enemies' ship is to be hit, and something else that flies by.
   What is left of the enemies' ship decides how many enemies come over; then the bosses are there. */

enum {
    SHELL_NUM = 15
};

class EnemyShip;
class UFO;

class cR501 {
public:
    enum {
        LAYER_NUM = 10,      /* the layers of the sea, 1 to 10 */
        LAYER_PIECE_NUM = 16,
        SKY_NUM = 10,
        BOSS_SHIP_NUM = 4
    };
    enum eState {
        STATE_GAME,
        STATE_JUMP, /* the ship is empty: the room begins again for the bosses */
        STATE_JUMP_WAIT,
        STATE_BOSS
    };

    cR501();
    /* the ones that are static are tasks */
    static void EnemyShipTask(cR501 *room);
    static void UFOTask(cR501 *room);
    static void CannonTask(cR501 *room);
    void Move();
    static void EventTask(cR501 *room);
    void MakeBoss1();
    void MakeBoss2();
    static void EmControlTask(cR501 *room);
    static void BossControlTask();
    static int NumberEm();  /* the enemies that live */
    static int NumberNpc(); /* the others that live */
    static void VillagerTask(cR501 *room);
    void MoveScroll();

    cObj *m_pLayer[LAYER_NUM][LAYER_PIECE_NUM]; /* 0x000 */
    cObj *m_pSky[SKY_NUM];                      /* 0x280 */
    cObj *m_pBossShip[BOSS_SHIP_NUM];           /* 0x2A8 */
    f32 m_LayerZ[LAYER_NUM];                    /* 0x2B8 */
    u16 field_0x2e0;                            /* 0x2E0 */
    f32 m_Pitch;                                /* 0x2E4 the ship goes up and down, in turns */
    cIDBase m_Id;                               /* 0x2F0 */
    int m_State;                                /* 0x340 eState */
    cOmBase *m_pShell[SHELL_NUM];               /* 0x344 */
    EnemyShip *m_pShip;                         /* 0x380 */
    UFO *m_pUFO;                                /* 0x384 */
    cOmBase *m_pUFOModel;                       /* 0x388 */
    u8 m_IsCannonEnd;                           /* 0x38C */
    int m_JumpTimer;                            /* 0x390 */
    f32 m_ScrollZ;                              /* 0x394 */
    u8 m_IsVillager;                            /* 0x398 the man can be spoken to */
    u8 m_IsFadeOut;                             /* 0x399 */
    /* size 0x3A0 */
};

static cR501 *pRoom;

void R501Init() {
    pRoom = new cR501;
    getCockpit()->m_MiddleBoss.roomInit();
}

void R501Move() {
    if (pRoom) {
        pRoom->Move();
    }
}

INCLUDE_ASM(__5cR501);

INCLUDE_ASM(EnemyShipTask__5cR501P5cR501);

INCLUDE_ASM(UFOTask__5cR501P5cR501);

INCLUDE_ASM(CannonTask__5cR501P5cR501);

INCLUDE_ASM(Move__5cR501);

INCLUDE_ASM(EventTask__5cR501P5cR501);

void cR501::MakeBoss1() {
    g_EmManage.ReleaseEmAll();
    g_EmdManager.clear();
    g_EmSet.rewriteDataSet(SearchData(Sys.m_pRoomData, "EMS", 1));
}

INCLUDE_ASM(MakeBoss2__5cR501);

INCLUDE_ASM(EmControlTask__5cR501P5cR501);

INCLUDE_ASM(BossControlTask__5cR501);

int cR501::NumberEm() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *em = p->m_pEm;
        if (em && isIdInRange(em->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(em->m_Id, OBJ_ID_EMA0, OBJ_ID_OM) && em->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}

int cR501::NumberNpc() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *em = p->m_pEm;
        if (em && isIdInRange(em->m_Id, OBJ_ID_EM, OBJ_ID_OM) && isIdInRange(em->m_Id, OBJ_ID_EMA0, OBJ_ID_OM) && em->checkDeadFlag() != true) {
            num++;
        }
    }
    return num;
}

INCLUDE_ASM(VillagerTask__5cR501P5cR501);

INCLUDE_ASM(MoveScroll__5cR501);

INCLUDE_ASM(func_00002C50);

INCLUDE_ASM(_GLOBAL_$I$D__GodHand_Prog_st5_r501.cppmGcaaa);
