#include <new>
#include <stl_algobase.h>
#include "bit.h"
#include "cCamManager.h"
#include "cCockpit.h"
#include "cCollisionScroll.h"
#include "cCoreSave.h"
#include "cDataManager.h"
#include "cDvd.h"
#include "cEm00.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "cHeap.h"
#include "cIDBase.h"
#include "cIDManager.h"
#include "cObjBaseArray.h"
#include "cOmBase.h"
#include "cPlBase.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cScrArray.h"
#include "capVu0.h"
#include "dbObj.h"
#include "include_asm.h"
#include "math.h"
#include "objId.h"
#include "objScroll.h"
#include "pl00.h"
#include "range.h"
#include "setScrollFlagScrollLayer.h"
#include "stageData.h"
#include "string.h"
#include "Sys.h"
#include "types.h"
#include "vec.h"

/* The room is the deck of a ship. A lever starts a game with a cannon: the enemies' ship is to be hit, and something else that flies by.
   What is left of the enemies' ship decides how many enemies come over; then the bosses are there. */

enum {
    SHELL_NUM = 15
};

class UFO {
public:
    enum eState {
        STATE_WAIT,
        STATE_START,
        STATE_ENTER,
        STATE_FLY,
        STATE_LEAVE_START,
        STATE_LEAVE,
        STATE_REST_START,
        STATE_REST,
        STATE_FALL
    };
    enum {
        ANIM_ENTRY,
        ANIM_ENTRY2,
        ANIM_RETIRE
    };

    cVec WorldPosition() const { return m_Center + m_Pos + cVec(0.0f, capVu0Sin(m_Swing * (PI * 2.0f) - PI), 0.0f); }
    void move();

    static const f32 Size;
    static const u8 EntryPattern[];
    static const u8 EntryPattern2[];
    static const u8 RetirePattern[];
    static const char *UFOMeshNames[];
    static const u8 *AnimationTable[];

    cOmBase *m_pModel;  /* 0x00 */
    f32 m_RotZ;         /* 0x04 in turns, like the next two */
    f32 m_Roll;         /* 0x08 it rolls from side to side */
    f32 m_Swing;        /* 0x0C up and down */
    f32 m_ShipZ;        /* 0x10 where the ship is */
    int m_State;        /* 0x14 eState */
    cVec m_Pos;         /* 0x20 from m_Center */
    cVec m_Speed;       /* 0x30 */
    f32 m_Alpha;        /* 0x40 */
    cVec m_Center;      /* 0x50 */
    int m_Damage;       /* 0x60 */
    int m_AnimNo;       /* 0x64 */
    int m_AnimFrame;    /* 0x68 -1: the animation is over */
    f32 m_Scale;        /* 0x6C */
    f32 m_Timer;        /* 0x70 */
    cVec m_LeaveSpeed;  /* 0x80 */
    u8 m_IsStraight;    /* 0x90 */
    u8 m_IsRetire;      /* 0x91 it does not come again */
    u8 m_IsFallen;      /* 0x92 */
    /* size 0xA0 */
};

const f32 UFO::Size = 0.21f;
const u8 UFO::EntryPattern[] = {3, 3, 2, 2, 1, 1, 0, 0, 0xFF};
const u8 UFO::EntryPattern2[] = {3, 3, 3, 2, 3, 3, 2, 3, 2, 3, 2, 2, 2, 1, 2, 1, 1, 2, 1, 1, 0, 1, 0, 0, 1, 0, 0xFF};
const u8 UFO::RetirePattern[] = {0, 0, 1, 1, 2, 2, 3, 3, 0xFF};
const char *UFO::UFOMeshNames[] = {"ufo1", "ufo2", "ufo3", "ufo4"};
const u8 *UFO::AnimationTable[] = {EntryPattern, EntryPattern2, RetirePattern};

class EnemyShip {
public:
    enum eState {
        STATE_START_WAIT,
        STATE_GAME_START_WAIT,
        STATE_MOVE,
        STATE_FIRE,
        STATE_WAIT,
        STATE_TO_PLAYER,
        STATE_END,
        STATE_SINKING,
        STATE_NUM
    };
    enum { PARTS_NUM = 8 };

    struct Ship {
        cVec WorldPosition() const {
            if (m_State == STATE_TO_PLAYER || m_State == STATE_END) {
                return m_Pos;
            }
            return m_Center + m_Pos + cVec(0.0f, m_Height, 0.0f);
        }

        int m_State;     /* 0x00 eState */
        cVec m_Pos;      /* 0x10 */
        cVec m_Center;   /* 0x20 */
        cVec m_Start;    /* 0x30 where it stands beside the ship of the player */
        cVec m_Target;   /* 0x40 */
        cVec m_Rot;      /* 0x50 */
        f32 m_Height;    /* 0x60 it goes up and down with the waves */
        f32 m_Speed;     /* 0x64 */
        int m_MoveNum;   /* 0x68 */
        f32 m_Alpha;     /* 0x6C */
        int m_Timer;     /* 0x70 */
        int m_Damage;    /* 0x74 */
        u8 m_IsEnd;      /* 0x78 the game is over */
        u8 m_IsSunk;     /* 0x79 nothing is left of it */
        u8 m_IsLost;     /* 0x7A it was hit often enough */
        u8 m_IsLeaving;  /* 0x7B it is on its way to the player */
        f32 m_Scale;     /* 0x7C */
        u8 m_IsTarget;   /* 0x80 */
        UFO *m_pUFO;     /* 0x84 */
        /* size 0x90 */
    };

    static void StartWait(Ship &ship) { ship.m_Alpha = 0.0f; }
    static void GameStartWait(Ship &ship) {
        if (--ship.m_Timer <= 0) {
            ship.m_State = STATE_MOVE;
        }
        ship.m_Alpha = 0.0f;
    }
    static void StateMove(Ship &ship);
    static void StateFire(Ship &ship) {}
    static void StateWait(Ship &ship);
    static void StateToPlayer(Ship &ship) {
        cVec dir(ship.m_Target - ship.m_Pos);
        f32 length = sqrtf(dir.magnitudeSq());
        ship.m_Alpha += (1.0f - ship.m_Alpha) * 0.1f;
        if (length < 0.5f) {
            ship.m_Pos = ship.m_Target;
            ship.m_State = STATE_END;
        }
        ship.m_Pos += dir.normalize() * ship.m_Speed;
    }
    static void StateEnd(Ship &ship) {}
    static void StateSinking(Ship &ship) {
        ship.m_Alpha = maxF(ship.m_Alpha - 0.015f, 0.0f);
        ship.m_Pos.x += (ship.m_Timer & 1) ? -1.0f : 1.0f;
        ship.m_Pos.y -= 0.05f;
        if (--ship.m_Timer <= 0) {
            ship.m_IsEnd = 1;
            ship.m_State = STATE_END;
            ship.m_IsSunk = 1;
        }
    }

    static const f32 ShipSize;
    static void (*const StateFunctions[])(Ship &);

    cObj *m_pParts[PARTS_NUM]; /* 0x00 */
    Ship m_Ship;               /* 0x20 */
    /* size 0xB0 */
};

const f32 EnemyShip::ShipSize = 0.35f;
void (*const EnemyShip::StateFunctions[])(EnemyShip::Ship &) = {StartWait, GameStartWait, StateMove, StateFire, StateWait, StateToPlayer, StateEnd, StateSinking};

/* the mark where a shell would hit */
class Site {
public:
    enum { WORK_NUM = 3 };

    void SetView(bool isView) {
        if (isView) {
            m_pWork[0]->show();
        } else {
            m_pWork[0]->hide();
        }
    }

    static const f32 TargetScaleVector;

    cIDWork *m_pWork[WORK_NUM]; /* 0x00 */
    f32 m_TargetScale;          /* 0x0C */
    f32 m_Scale;                /* 0x10 */
    f32 m_ScaleSpeed;           /* 0x14 */
    f32 m_AlphaRate;            /* 0x18 */
    /* size 0x1C */
};

const f32 Site::TargetScaleVector = 0.05f;

/* the parts of the screen with the hits and the gold. GUESS: the name */
class CannonPanel {
public:
    enum {
        WORK_DAMAGE_BACK,   /* what is there while the game runs */
        WORK_DAMAGE_BACK2,
        WORK_DAMAGE1,       /* one digit */
        WORK_DAMAGE2,       /* two digits */
        WORK_HIT_GOLD,      /* for one hit */
        WORK_HIT_NUM,
        WORK_HIT_TOTAL,
        WORK_UFO_GOLD,
        WORK_CLEAR_GOLD,
        WORK_TOTAL,
        WORK_HIT_TEXT,
        WORK_UFO_TEXT,
        WORK_CLEAR_TEXT,
        WORK_TOTAL_TEXT,
        WORK_CLEAR,         /* the ship is sunk */
        WORK_NUM
    };

    cIDWork *m_pWork[WORK_NUM]; /* 0x00 */
};

class CannonGame {
public:
    enum eState {
        STATE_NEUTRAL,
        STATE_FIRE,
        STATE_NUM
    };

    /* GUESS: the name */
    struct Shell {
        cOmBase *m_pObj; /* 0x00 */
        cVec m_Speed; /* 0x10 */
        int m_Life;   /* 0x20 */
        u8 m_IsDead;  /* 0x24 */
        int m_Delay;  /* 0x28 frames until it can hit the scenery */
        u8 m_IsHit;   /* 0x2C */
        /* size 0x30 */
    };

    struct Cannon {
        int m_State;                /* 0x00 eState */
        f32 m_Pitch;                /* 0x04 */
        f32 m_PitchSpeed;           /* 0x08 */
        f32 m_Yaw;                  /* 0x0C */
        f32 m_YawSpeed;             /* 0x10 */
        int m_Wait;                 /* 0x14 frames that it does not move */
        int m_Reload;               /* 0x18 frames until the next shot */
        Shell *m_pShell[SHELL_NUM]; /* 0x1C */
        u8 m_ShakeCount;            /* 0x58 0: the picture stands still */
        /* size 0x5C */
    };

    static void StateNeutral(Cannon &cannon);
    static void StateFire(Cannon &cannon) {}
    void setgamecamera() {
        CamManager.setSubScrCamera(0);
        CamManager.m_SubScrCamera.m_Pos = CameraTranslation;
        CamManager.m_SubScrCamera.m_Target = CameraTarget;
        CamManager.m_SubScrCamera.m_Rot = CamManager.m_SubScrCamera.calcRotation(CameraTarget, CameraTranslation);
    }
    void game();
    void result();

    static void (*const StateFunctions[])(Cannon &);
    static const f32 CannonInitialPitch;
    static const f32 CannonPitchSpeed;
    static const f32 CannonYawSpeed;
    static const f32 CannonPitchSpeedFriction;
    static const f32 CannonYawSpeedFriction;
    /* for the levels 4 and 5 */
    static const f32 CannonPitchSpeed5;
    static const f32 CannonYawSpeed5;
    static const f32 CannonPitchSpeedFriction5;
    static const f32 CannonYawSpeedFriction5;
    static const cVec CameraTranslation;
    static const cVec CameraTarget;
    static const cVec CannonPosition;

    cObj *m_pBase;       /* 0x00 */
    cObj *m_pCannon;     /* 0x04 */
    Cannon m_Cannon;     /* 0x08 */
    EnemyShip *m_pShip;  /* 0x64 */
    UFO *m_pUFO;         /* 0x68 */
    int m_HitTimer;      /* 0x6C -1: nothing was hit */
    u8 m_IsFadeOut;      /* 0x70 the picture is dark after the result */
    Site m_Site;         /* 0x74 */
    CannonPanel m_Panel; /* 0x90 */
    cIDBase *m_pId;      /* 0xCC */
    cIDWork *m_pHitWork; /* 0xD0 */
    f32 m_HitSpeed;      /* 0xD4 */
    f32 m_HitY;          /* 0xD8 */
    /* size 0xDC */
};

void (*const CannonGame::StateFunctions[])(CannonGame::Cannon &) = {StateNeutral, StateFire};
const f32 CannonGame::CannonInitialPitch = -3.0f * (PI / 180.0f);
const f32 CannonGame::CannonPitchSpeed = 0.07f * (PI / 180.0f);
const f32 CannonGame::CannonYawSpeed = 0.08f * (PI / 180.0f);
const f32 CannonGame::CannonPitchSpeedFriction = 0.8f;
const f32 CannonGame::CannonYawSpeedFriction = 0.8f;
const f32 CannonGame::CannonPitchSpeed5 = 0.05f * (PI / 180.0f);
const f32 CannonGame::CannonYawSpeed5 = 0.06f * (PI / 180.0f);
const f32 CannonGame::CannonPitchSpeedFriction5 = 0.92f;
const f32 CannonGame::CannonYawSpeedFriction5 = 0.92f;

class cR501 {
public:
    enum {
        LAYER_NUM = 10,      /* the layers of the sea, 1 to 10 */
        LAYER_PIECE_NUM = 16,
        SKY_NUM = 10,
        BOSS_SHIP_NUM = 4
    };
    enum {
        ID_DATA_CANNON = 24 /* eIdData of the file */
    };
    enum eState {
        STATE_GAME,
        STATE_JUMP, /* the ship is empty: the room begins again for the bosses */
        STATE_JUMP_WAIT,
        STATE_BOSS
    };

    /* in the table of the enemies */
    enum { NO_END = 0xFE, NO_GROUP_END = 0xFF };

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

    enum { ROOM_FLAG_BOSS = 0x40000000 };

    static const f32 ShipSpeed;
    static const f32 ShipPitch1;
    static const f32 ShipPitch2;
    static const f32 ShipPitchSpeed;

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

const f32 cR501::ShipSpeed = 0.11f;
const f32 cR501::ShipPitch1 = 0.9f;
const f32 cR501::ShipPitch2 = 0.3f;
const f32 cR501::ShipPitchSpeed = 0.002f;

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

cR501::cR501() {
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_BOSS) {
        m_State = STATE_BOSS;
    } else {
        m_State = STATE_GAME;
    }
    field_0x2e0 = 0xFFFF;
    memset(m_pLayer, 0, sizeof(m_pLayer));
    memset(m_pSky, 0, sizeof(m_pSky));
    memset(m_pBossShip, 0, sizeof(m_pBossShip));
    m_Pitch = 0.0f;
    for (int i = 0; i < SHELL_NUM; i++) {
        m_pShell[i] = (cOmBase *)CreateObj(OBJ_ID_OMB2, OBJ_ID_NONE);
        if (m_pShell[i]) {
            m_pShell[i]->Initialize();
            m_pShell[i]->setPos(cVec(*(const cVec *)V0001));
            m_pShell[i]->m_FadeFar = 5000;
        }
    }
    m_pUFOModel = (cOmBase *)CreateObj(OBJ_ID_OL27, OBJ_ID_NONE);
    if (m_pUFOModel) {
        m_pUFOModel->Initialize();
        m_pUFOModel->setPos(cVec(*(const cVec *)V0001));
        m_pUFOModel->m_FadeFar = 5000;
        m_pUFOModel->m_ModelFlag |= 2;
    }
    m_pShip = 0;
    m_IsCannonEnd = 0;
    m_ScrollZ = 0.0f;
    bitOn(Sys.m_Flag5ec, 31);
    bitOn(Sys.m_Flag5ec, 30);
    {
        char path[64];
        void *pFile;
        getIDManager()->getLocalFileName(path, "idSt5Cannon", -1);
        Dvd.CheckWait(Dvd.ReadAlloc(path, &pFile, RoomHeap, DVD_ID_NONE, 0, 0, 0));
        IDSys->pManager->setIDData((eIdData)ID_DATA_CANNON, (u32 *)pFile);
    }
    m_Id.initialize((eIdData)ID_DATA_CANNON, (eIdNo)0);
    m_Id.restartAnim();
    for (int i = 0; i < LAYER_NUM; i++) {
        int num = 0;
        for (cObj **p = scrArray.m_pList->begin(); p < scrArray.m_pList->end(); p++) {
            if ((*p)->field_0x2fd == i + 1) {
                cObj *piece = *p;
                piece->m_FadeFar = 3500;
                piece->m_FadeWidth = 250;
                m_pLayer[i][num++] = piece;
                m_LayerZ[i] = ((objScroll *)piece)->m_pInfo->m_Pos[2];
                if (num == LAYER_PIECE_NUM) {
                    break;
                }
            }
        }
    }
    {
        int num = 0;
        for (cObj **p = scrArray.m_pList->begin(); p < scrArray.m_pList->end(); p++) {
            if ((*p)->field_0x2fd == 15) {
                m_pSky[num++] = *p;
                if (num == SKY_NUM) {
                    break;
                }
            }
        }
    }
    {
        int num = 0;
        for (cObj **p = scrArray.m_pList->begin(); p < scrArray.m_pList->end(); p++) {
            if ((*p)->field_0x2fd == 65) {
                m_pBossShip[num++] = *p;
                if (num == BOSS_SHIP_NUM) {
                    break;
                }
            }
        }
    }
    displayScrollLayer(65, false);
    displayScrollLayer(20, false);
    g_CollScr.SetCollEnable("High_WAL", false);
    Sce()->taskExec((void *)CannonTask, this, -1);
    g_CollScr.SetCollEnable("EmShWAL2", false);
    cObj *cannon = scrArray.SearchScroll("Cannon");
    cObj *base = scrArray.SearchScroll("dai");
    cannon->setRotationOrder(4);
    base->m_Rot.y = 0.0f;
    cannon->m_Rot.y = 0.0f;
    cannon->m_Rot.x = CannonGame::CannonInitialPitch;
    base->calcParts();
    cannon->calcParts();
    if (m_State == STATE_BOSS) {
        MakeBoss1();
        MakeBoss2();
        Sce()->taskExec(BossControlTask, -1);
    } else {
        int no = Sce()->taskExec((void *)EmControlTask, this, -1);
        Sce()->setTaskNoStop(no);
        no = Sce()->taskExec((void *)UFOTask, this, -1);
        Sce()->setTaskNoStop(no);
        no = Sce()->taskExec((void *)EnemyShipTask, this, -1);
        Sce()->setTaskNoStop(no);
        m_IsVillager = 1;
        Sce()->taskExec((void *)VillagerTask, this, -1);
    }
    m_IsFadeOut = 0;
}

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

void cR501::MakeBoss2() {
    cEmWrap em0(0);
    cEmWrap em1(1);
    cEmWrap em2(2);
    cEmWrap em3(3);
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    g_EmSet.setEm(em2.m_No);
    g_EmSet.setEm(em3.m_No);
    em0.setGoto(cVec(0.0f, 1.5f, 0.0f), EM00_GOTO_2, 0, 999999.9f);
    em1.setGoto(cVec(0.0f, 1.5f, 0.0f), EM00_GOTO_2, 0, 999999.9f);
    em2.setGoto(cVec(0.0f, 1.5f, 0.0f), EM00_GOTO_2, 0, 999999.9f);
    em3.setGoto(cVec(0.0f, 1.5f, 0.0f), EM00_GOTO_2, 0, 999999.9f);
    ((pl00 *)Getplayer())->clearMotionCam(0, 1);
    g_CollScr.SetCollEnable("EmShWAL2", false);
    displayScrollLayer(80, false);
}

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
