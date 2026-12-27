/* r022, not begun: the class cR022 as it was used for the drafts (3 of 20 match untouched), copied from cR021. The places m_pWork 0 to 5 are right; 17 is WORK_GOLD_ALL, 18 to 21 WORK_DIFFICULTY, 22 WORK_GET, 26 in all; what stands behind them is not known. */
#include <new>
#include "bit.h"
#include "cCoreSave.h"
#include "cDoor.h"
#include "cDvd.h"
#include "cEvent.h"
#include "cGame.h"
#include "cHeap.h"
#include "cIDBase.h"
#include "cIDManager.h"
#include "cRoomSave.h"
#include "cSaveManager.h"
#include "cScenario.h"
#include "cSnd.h"
#include "cSubScr.h"
#include "cWorldTime.h"
#include "classFADE.h"
#include "memory.h"
#include "objId.h"
#include "pad.h"
#include "types.h"
#include "vec.h"
class cR022 {
public:
    /* m_State; the first ones stand in the order in which the parts come in */
    enum {
        STATE_INIT = 0,
        STATE_CLEAR_TIME = 1,
        STATE_CONTINUE = 2,
        STATE_DEAD_MAN = 3,
        STATE_EM_LV = 4,
        STATE_GOLD = 5,
        STATE_GOLD_END = 6,
        STATE_FADE_OUT = 7,
        STATE_EVENT = 8, /* to the scene that ends the stage */
        STATE_MAP = 9,   /* here the room begins when the scene is over */
        STATE_MAP_WAIT = 10,
        STATE_JUMP = 11
    };
    /* m_Step of the parts */
    enum {
        STEP_START = 0,
        STEP_IN = 1, /* the line comes in from the right */
        STEP_COUNT = 2,
        STEP_COUNT_GOLD = 3,
        STEP_END = 4
    };
    /* places in m_pWork */
    enum {
        WORK_ALL = 0,
        WORK_TIME = 1, /* the lines */
        WORK_CONTINUE = 2,
        WORK_DEAD_MAN = 3,
        WORK_EM_LV = 4,
        WORK_GOLD = 5,
        WORK_GET = 6,
        WORK_TIME_GOLD = 7, /* the numbers in them */
        WORK_SECOND = 8,
        WORK_MINUTE = 9,
        WORK_HOUR = 10,
        WORK_CONTINUE_GOLD = 11,
        WORK_CONTINUE_NUM = 12,
        WORK_DEAD_MAN_GOLD = 13,
        WORK_DEAD_MAN_NUM = 14,
        WORK_GOLD_NUM = 15,
        WORK_EM_NUM = 16, /* enemies of each level */
        WORK_EM_GOLD = 20,
        WORK_GET_MESS = 23,
        WORK_EM_RATE = 25, /* gold for one enemy of each level */
        WORK_GOLD_ALL = 29,
        WORK_DIFFICULTY = 30, /* GUESS: some of them are dark, by the difficulty */
        WORK_NUM = 26
    };
    void Init();
    void move();
    void tranc();
    void Fin();
    void move_Gold();
    void move_ClearTime();
    void move_EM_LV();
    void move_Result_Out();
    void move_Continue();
    void move_Dead_man();
    void move_Get();
    void setRoomJump();
    void setEventJump();
    void setInnEventJump();
    int CuntGold(int *pGold, int goal); /* 1: it has reached the goal */
    int move_Save();                    /* 1: over */
    s16 m_State;                /* 0x000 */
    s16 m_Step;                 /* 0x002 */
    s16 m_Count;                /* 0x004 GUESS: the name; nothing reads it */
    cIDBase m_Id;               /* 0x010 */
    cIDWork *m_pWork[WORK_NUM]; /* 0x060 */
    int m_Gold;
    int m_TimeGold;
    int m_DeadManGold;
    int m_Timer;
};
#include "include_asm.h"
