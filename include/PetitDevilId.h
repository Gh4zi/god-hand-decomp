/* What the fight with the small devils shows on the screen: the rules, the time, the prize and the words at the start and at the end. */
#ifndef PETITDEVILID_H
#define PETITDEVILID_H

#include "types.h"
#include "bit.h"
#include "cIDBase.h"
#include "CustomIDWork.h"

class PetitDevilId {
public:
    /* the parts of the first group */
    enum eId1 {
        ID1_FADE,
        ID1_BOARD, /* ID1_BOARD_NUM of them */
        ID1_RULE_TITLE = 11,
        ID1_RULE,
        ID1_NUM /* all */
    };
    /* the parts of the second group */
    enum eId2 {
        ID2_0,
        ID2_1,
        ID2_FIGHT,
        ID2_FIGHT_LIGHT,
        ID2_YOU_WIN,
        ID2_5,
        ID2_TIME_UP,
        ID2_TIME,
        ID2_TIME_MINUTE,
        ID2_TIME_SECOND,
        ID2_TIME_HUNDREDTH,
        ID2_TIME_MARK, /* GUESS: between the numbers */
        ID2_PRIZE,
        ID2_PRIZE_1,
        ID2_PRIZE_2,
        ID2_PRIZE_3,
        ID2_NUM /* all */
    };
    enum {
        ID_DATA_PETIT_DEVIL = 31, /* eIdData of the file */
        MESS_RULE_TITLE = 0x2000,
        WIN_CONDITION_NUM = 2
    };
    /* numbers of the bits of m_Flag */
    enum {
        BIT_FIGHT = 1,
        BIT_YOU_WIN = 2,
        BIT_TIME_UP = 3
    };
    /* m_FightStep */
    enum {
        FIGHT_IN,
        FIGHT_WAIT,
        FIGHT_OUT,
        FIGHT_END
    };
    /* m_YouWinStep, m_TimeUpStep */
    enum {
        STEP_IN,
        STEP_LIGHT,
        STEP_END
    };

    PetitDevilId();
    ~PetitDevilId();
    int Initialize(); /* 0: the file cannot be read */
    void Move();
    void Trans();
    void Disp(eId1 no, bool isDisp);
    void Disp(eId2 no, bool isDisp);
    void SetWinCondition(bool isDisp, u8 no);
    void SetFade(bool isDisp, COL from, COL to, u16 frames);
    void SetTime(bool isDisp, f32 frames, bool isWarning); /* isWarning: red for the last ten seconds */
    void SetFight();
    void ExecFight();
    void SetYouWin(bool isDisp);
    void ExecYouWin();
    void SetTimeUp();
    void ExecTimeUp();
    void PrizeDisp(bool isDisp, int prize);

    u32 m_Flag;                    /* 0x000 */
    cIDBase m_Id1;                 /* 0x010 */
    CustomIDWork m_Work1[ID1_NUM]; /* 0x060 */
    cIDBase m_Id2;                 /* 0x6B0 */
    CustomIDWork m_Work2[ID2_NUM]; /* 0x700 */
    int m_FightStep;               /* 0xEC0 */
    int m_FightTimer;              /* 0xEC4 */
    int m_YouWinStep;              /* 0xEC8 */
    int m_YouWinTimer;             /* 0xECC */
    int m_TimeUpStep;              /* 0xED0 */
    int m_TimeUpTimer;             /* 0xED4 */
    /* size 0xEE0 */
};

#endif
