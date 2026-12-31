#include <new>

#include "bit.h"
#include "cCollisionScroll.h"
#include "cEmManage.h"
#include "cEmSetParam.h"
#include "cEmWrap.h"
#include "classFADE.h"
#include "cObjBaseArray.h"
#include "cOmb0.h"
#include "cScenario.h"
#include "cSceAtManager.h"
#include "cScrArray.h"
#include "cSnd.h"
#include "espSys.h"
#include "include_asm.h"
#include "motion_math.h"
#include "objId.h"
#include "pad.h"
#include "pl00.h"
#include "string.h"
#include "Sys.h"
#include "turn.h"
#include "types.h"
#include "vec.h"

/* The player rolls a big ball along a floor that is live from time to time, until it falls into a hole. */
class cR505 {
public:
    enum {
        FLOOR_NUM = 4,
        SPARK_NUM = 3
    };
    /* what a step in the table of the sparks does */
    enum {
        SPARK_WAIT,
        SPARK_ON,
        SPARK_OFF
    };

    cR505();
    void Move();
    static void ElectricDemoTask(cR505 *room);
    static void ElectricTask(cR505 *room);
    static void HoleTask(cR505 *room);

    /* GUESS: the name; how bright the floor is */
    void setFloorAlpha(f32 alpha) {
        for (int i = 0; i < FLOOR_NUM && m_pFloor[i]; i++) {
            m_pFloor[i]->m_Color.w = alpha;
        }
    }

    cOmb0 *m_pBall;               /* 0x00 */
    cObj *m_pFloor[FLOOR_NUM];     /* 0x04 the pieces of the scenery that light up */
    int m_BlinkCount;             /* 0x14 frames */
    f32 m_BlinkTime;              /* 0x18 frames from one light to the next, 0: dark */
    f32 m_Time;                   /* 0x1C seconds; it begins again after 13 */
    bool m_IsLive;                /* 0x20 the floor hurts */
    int m_SparkNo[SPARK_NUM];     /* 0x24 the step in the table */
    int m_SparkTimer[SPARK_NUM];  /* 0x30 frames until the next step */
    f32 m_BeepTimer;              /* 0x3C */
    f32 m_BeepTime;               /* 0x40 frames from one beep to the next, 0: none, -1: the last one */
    bool m_IsDemo;                /* 0x44 the scene that shows the floor */
    bool m_IsEnd;                 /* 0x45 the ball is in the hole */
    /* size 0x48 */
};

enum {
    AT_ROOM = 0,
    AT_FLOOR0 = 1,
    AT_FLOOR1 = 3,
    AT_FLOOR2 = 4,
    AT_HOLE = 5,
    AT_DEMO = 6
};

static cR505 *pRoom;
inline cR505 *&Room() { return pRoom; }

void R505Init() {
    Room() = new cR505;
}

void R505Move() {
    if (Room()) {
        Room()->Move();
    }
}

cR505::cR505() {
    m_pBall = (cOmb0 *)objbaseArray.SearchOM("oms000");
    memset(m_pFloor, 0, sizeof(m_pFloor));
    m_BlinkCount = 0;
    m_BlinkTime = 0.0f;
    m_Time = 0.0f;
    m_IsLive = false;
    m_BeepTimer = 0.0f;
    m_BeepTime = 0.0f;
    m_IsDemo = false;
    m_IsEnd = false;
    g_SceAt.SetDisable(AT_FLOOR0);
    g_SceAt.SetDisable(AT_FLOOR1);
    g_SceAt.SetDisable(AT_FLOOR2);
    int num = 0;
    for (cObj **p = scrArray.m_pList->begin(); p < scrArray.m_pList->end(); p++) {
        if ((*p)->field_0x2fd != 5) {
            continue;
        }
        m_pFloor[num++] = *p;
        if (num == FLOOR_NUM) {
            break;
        }
    }
    Sce()->taskExec((void *)ElectricDemoTask, this, -1);
    int no = Sce()->taskExec((void *)ElectricTask, this, -1);
    Sce()->setTaskNoStop(no);
    Sce()->taskExec((void *)HoleTask, this, -1);
    g_CollScr.SetCollEnable("EX_WAL01", false);
    g_CollScr.SetCollEnable("EX_FLR01", false);
}

/* neither the player nor the ball gets past the other one; x and z of the room are x and y here */
void cR505::Move() {
    cPlBase *player = Getplayer();
    if (player && m_pBall) {
        cVec front(1.0f, 0.0f, 0.0f);
        cVec side = front.cross(cVec(*(const cVec *)V0101));
        side.y = 0.0f;
        side = side.normalize();
        cVec center(m_pBall->m_pPos->x, m_pBall->m_pPos->z, 0.0f);
        cVec side2(side.x, side.z, 0.0f);
        cVec pos(player->m_pPos->x, player->m_pPos->z, 0.0f);
        cVec front2(front.x, front.z, 0.0f);
        center -= front2 * 2.25f;
        int result = chack_point_line(center + side2, center - side2, pos);
        Sce()->debugPrint("cpl:%d", result);
        if (g_SceAt.isHit(AT_ROOM, SCE_HIT_0) && result >= 0) {
            cVec point;
            GetPointCalcPointLine(center + side2, center - side2, pos, &point);
            player->m_pPos->x = point.x;
            player->m_pPos->z = point.y;
        }
        cVec end(85.8f, 161.7f, 0.0f);
        if (chack_point_line(end + side2, end - side2, *m_pBall->m_pPos) < 0) {
            m_pBall->m_pPos->x = end.x;
        }
    }
}

/* shows the floor when the player comes near it */
void cR505::ElectricDemoTask(cR505 *room) {
    while (g_SceAt.isHit(AT_DEMO, SCE_HIT_0) != 1) {
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    room->m_IsDemo = true;
    room->m_Time = 11.0f;
    Sce()->setCam("A00");
    Sce()->waitCam();
    room->m_IsDemo = false;
    Sce()->endSoftEvent();
    room->m_pBall->SetCollision();
    Sce()->exit();
}

INCLUDE_ASM(ElectricTask__5cR505P5cR505);

/* the ball falls into the hole: a scene, and the way over it is free */
void cR505::HoleTask(cR505 *room) {
    if (!room->m_pBall) {
        Sce()->exit();
    }
    while (g_SceAt.AtHitCheckNo(*room->m_pBall->m_pPos, AT_HOLE) != 1) {
        Sce()->sleep(1);
    }
    Fade.start(0, FADE_KEEP | FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0, 0xFF000000, 15);
    room->m_IsEnd = true;
    KeyStop();
    int isReset = 0;
    while (!Sce()->isEventStartOk()) {
        if (!isReset && Fade.isEnd()) {
            isReset = 1;
            ((pl00 *)Getplayer())->reset();
        }
        Sce()->sleep(1);
    }
    if (!isReset) {
        ((pl00 *)Getplayer())->reset();
    }
    bitOff(Sys.m_StopFlag[0], 25);
    Sce()->startSoftEvent(SOFT_EVENT_0);
    while (!Fade.isEnd()) {
        Sce()->sleep(1);
    }
    Fade.start(0, FADE_NO_ZTEST, FADE_BLEND_NORMAL, 0xFF000000, 0, 15);
    Sce()->setCam("A01");
    cVec pos(154.0f, 12.26f, 161.7f);
    *room->m_pBall->m_pPos = pos;
    room->m_pBall->m_PosOld = pos;
    room->m_pBall->getParts(0)->m_Rot.set(0.0f, 0.0f, (156.15f - pos.x - 0.15f) / 1.75f);
    Adjust_theta_vec(room->m_pBall->getParts(0)->m_Rot);
    room->m_pBall->m_Speed = cVec(0.1f, 0.0f, 0.0f);
    while (!Sce()->isCamEnd() && !(room->m_pBall->m_pPos->y <= 10.52f)) {
        Sce()->sleep(1);
    }
    Snd.SeCall(SE_BLK_2, 112, -1, -1, 0, 0);
    room->m_pBall->m_Speed = cVec(*(const cVec *)V0001);
    Sce()->sleep(15);
    cOmb0 *ball = room->m_pBall;
    ball->setLayerDisplay(0, false);
    ball->setLayerDisplay(64, true);
    ball->m_Rno1 = cOmb0::R1_OPEN;
    cEmWrap em(0);
    g_EmSet.setEm(em.m_No);
    em.setDropItem(OBJ_ID_ITEM_NONE);
    Sce()->sleep(90);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    g_CollScr.SetCollEnable("EX_FLR01", true);
    g_CollScr.SetCollEnable("EX_WAL02", false);
    room->m_pBall->ReleaseCollision();
    Sce()->exit();
}
