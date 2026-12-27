/* What the game with the cannons shows on the screen: the way it is played, and 3, 2, 1, go. */
#ifndef R301CANNONGAMEID_H
#define R301CANNONGAMEID_H

#include "types.h"
#include "bit.h"
#include "cIDBase.h"
#include "CustomIDWork.h"

class r301CannonGameId {
public:
    enum eId {
        ID_GO,
        ID_1,
        ID_2,
        ID_3,
        ID_HELP_BACK,
        ID_HELP,
        ID_NUM /* all */
    };
    enum {
        ID_DATA_CANNON = 23, /* eIdData of the file */
        MESS_HELP = 0x1004
    };
    /* m_Flag */
    enum {
        BIT_COUNT_DOWN = 0 /* number of a bit: the numbers are running */
    };
    /* m_Step */
    enum {
        STEP_3,
        STEP_2,
        STEP_1,
        STEP_GO,
        STEP_GO_OUT,
        STEP_LAST,
        STEP_END
    };

    r301CannonGameId();
    ~r301CannonGameId();
    int Initialize(); /* 0: the file cannot be read */
    void Release();
    void Move();
    void Trans();
    void IDDisp(eId no, bool isDisp);
    void SetCountDownAnim(bool isStart);
    void ExecCountDownAnim();
    void ExplanationDisp(bool isDisp);
    bool isCountDownEnd() const { return !bitTest(m_Flag, BIT_COUNT_DOWN); } /* GUESS: the name */

    u32 m_Flag;                  /* 0x000 */
    cIDBase m_Id;                /* 0x010 */
    CustomIDWork m_Work[ID_NUM]; /* 0x060 */
    s16 m_Step;                  /* 0x348 */
    s16 m_Timer;                 /* 0x34A */
    /* size 0x350 */
};

#endif
