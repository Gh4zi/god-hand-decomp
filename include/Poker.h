/* The game of poker in the casino. */
#ifndef POKER_H
#define POKER_H

#include "cOmTrump.h"
#include "PokerId.h"
#include "types.h"
#include "vec.h"

class cCamera;

/* asks for the menu of the developer */
#define KEY_POKER_TEST 0x0000080000000000UL

/* a card of the pack. GUESS: the name of the class */
class PokerCard {
public:
    /* the numbers of the bits in m_Flag */
    enum {
        FLAG_IN_PACK = 0,
        FLAG_HOLD = 1, /* the player keeps it */
        FLAG_HAND = 2, /* it is a part of the hand */
        FLAG_OPEN = 3,
        FLAG_MOVE = 4  /* it is being turned */
    };

    PokerCard();
    void Open(bool isMove);
    void OpenMove();
    void Close(bool isMove);
    void CloseMove();
    int GetNumber() { return m_pObj->m_NumberId; }

    cOmTrump *m_pObj; /* 0x0 */
    u32 m_Flag;       /* 0x4 */
    /* size 0x8 */
};

class Poker : public PokerId {
public:
    enum {
        SUIT_NUM = 4,
        NUMBER_NUM = 13,
        CARD_NUM = SUIT_NUM * NUMBER_NUM,
        TEST_CARD_NONE = CARD_NUM,
        HAND_NUM = 5,
        HAND_MOVE_FRAMES = 10, /* from the pack to its place */
        CARD_AWAY_FRAMES = 15,
        BET_UNIT = 100
    };

    /* the numbers of the bits in m_Flag */
    enum {
        FLAG_END = 0,     /* the player has left the table */
        FLAG_TEST = 1,    /* the menu of the developer, which is empty now */
        FLAG_DOUBLE = 2,  /* the player goes on for twice as much */
        FLAG_MAX_BET = 3, /* the cursor begins at the largest bet again */
        FLAG_CHEAT = 4    /* the second card is one that loses; never set */
    };

    /* m_Step */
    enum {
        STEP_START,
        STEP_BET, /* the cursor is on a button */
        STEP_MAX_BET,
        STEP_DEAL,
        STEP_EXIT,
        STEP_DEAL_CARD,
        STEP_HOLD, /* the player chooses the cards to keep */
        STEP_CHANGE_CARD,
        STEP_JUDGE,
        STEP_WIN,
        STEP_LOSE,
        STEP_CLEAR_CARD,
        STEP_DOUBLE_START,
        STEP_DOUBLE_CARD,
        STEP_DOUBLE_SELECT,
        STEP_DOUBLE_OPEN,
        STEP_DOUBLE_JUDGE,
        STEP_DOUBLE_WIN,
        STEP_DOUBLE_LOSE,
        STEP_DOUBLE_DRAW,
        STEP_DOUBLE_END,
        STEP_END
    };

    /* GetHand */
    enum {
        HAND_ROYAL_STRAIGHT_FLUSH,
        HAND_STRAIGHT_FLUSH,
        HAND_FOUR_CARD,
        HAND_FULL_HOUSE,
        HAND_FLUSH,
        HAND_STRAIGHT,
        HAND_THREE_CARD,
        HAND_TWO_PAIR,
        HAND_ONE_PAIR, /* from here on the player loses */
        HAND_NONE
    };

    /* m_Select, the question if the player goes on */
    enum {
        SELECT_YES,
        SELECT_NO
    };

    /* the sounds, of SE_BLK_0 and of SE_BLK_2 */
    enum {
        SE_DECIDE = 0x15E,
        SE_CURSOR = 0x15F,
        SE_CANCEL = 0x161,
        SE_CARD_MOVE = 0,
        SE_CARD_OPEN = 1
    };

    enum {
        BGM_LOSE = 0x28
    };

    /* PokerGameId::SetOtType */
    enum {
        OT_TYPE_BEHIND = 0, /* the cards fly over the picture */
        OT_TYPE_FRONT = 6
    };

    /* the four tables, in the order in which they stand in the room */
    enum ePokerType {
        POKER_TYPE_0,
        POKER_TYPE_1,
        POKER_TYPE_2,
        POKER_TYPE_3
    };

    Poker();
    void Initialize(ePokerType type);
    void Release();
    void SetDefaultDisp();
    void Main();
    void StepStart();
    void StepBet();
    void StepMaxBet();
    void StepDeal();
    void StepExit();
    void StepDealCard();
    void StepHold();
    void StepChangeCard();
    void StepJudge();
    void StepWin();
    void StepLose();
    void StepClearCard();
    void StepDoubleStart();
    void StepDoubleCard();
    void StepDoubleSelect();
    void StepDoubleOpen();
    void StepDoubleJudge();
    void StepDoubleWin();
    void StepDoubleLose();
    void StepDoubleDraw();
    void StepDoubleEnd();
    void StepEnd();
    void SetPokerCamera(cVec pos, cVec at);
    void ClearPokerCamera();
    void DrawCard(PokerCard **ppCard);
    void ResetCard();
    void GetSuitNum(u16 *pNum0, u16 *pNum1, u16 *pNum2, u16 *pNum3);
    /* the different numbers of the cards, sorted, and how many there are of each */
    void GetNumberNum(u16 *pNo0, u16 *pNum0, u16 *pNo1, u16 *pNum1, u16 *pNo2, u16 *pNum2,
                      u16 *pNo3, u16 *pNum3, u16 *pNo4, u16 *pNum4);
    bool IsRoyalStraightFlush();
    bool IsStraightFlush();
    bool IsFourCard();
    bool IsFullHouse();
    bool IsFlush();
    bool IsStraight();
    bool IsThreeCard();
    bool IsTwoPair();
    bool IsOnePair();
    int GetHand();
    void TestMain();
    int GetRandom(int min, int max);

    void SetStep(int step) {
        m_SubStep = 0;
        m_Step = step;
    }
    bool IsWaitEnd() {
        if (m_Wait == 0) {
            return true;
        }
        m_Wait--;
        return false;
    }
    void SetPrizeTable() {
        m_Game.SetPrize(HAND_ROYAL_STRAIGHT_FLUSH, m_Bet ? m_Bet * 50 : 50);
        m_Game.SetPrize(HAND_STRAIGHT_FLUSH, m_Bet ? m_Bet * 20 : 20);
        m_Game.SetPrize(HAND_FOUR_CARD, m_Bet ? m_Bet * 15 : 15);
        m_Game.SetPrize(HAND_FULL_HOUSE, m_Bet ? m_Bet * 10 : 10);
        m_Game.SetPrize(HAND_FLUSH, m_Bet ? m_Bet * 8 : 8);
        m_Game.SetPrize(HAND_STRAIGHT, m_Bet ? m_Bet * 8 : 8);
        m_Game.SetPrize(HAND_THREE_CARD, m_Bet ? m_Bet * 3 : 3);
        m_Game.SetPrize(HAND_TWO_PAIR, m_Bet ? m_Bet * 2 : 2);
    }

    int m_Type;                    /* 0x2E60 ePokerType */
    PokerCard m_Card[CARD_NUM];    /* 0x2E64 */
    PokerCard *m_pCard[HAND_NUM];  /* 0x3004 the cards of the player */
    PokerCard field_0x3018;        /* 0x3018 not used */
    u32 m_Flag;                    /* 0x3020 */
    u8 m_Step;                     /* 0x3024 */
    u8 m_SubStep;                  /* 0x3025 */
    int m_Wait;                    /* 0x3028 */
    int m_Timer;                   /* 0x302C */
    int m_MaxBet;                  /* 0x3030 */
    int m_Bet;                     /* 0x3034 */
    int m_Prize;                   /* 0x3038 */
    int m_Cursor;                  /* 0x303C the card on which it stands */
    int m_Select;                  /* 0x3040 */
    bool m_IsHigh;                 /* 0x3044 the player says that the next card is higher */
    u8 m_DoubleNum;                /* 0x3045 how often the player has won twice as much */
    int m_Hand;                    /* 0x3048 GetHand() */
    cCamera *m_pCamera;            /* 0x304C */
    u8 field_0x3050;               /* 0x3050 */
    s16 m_TestCard[HAND_NUM];      /* 0x3052 cards that are always dealt, or TEST_CARD_NONE */
    /* size 0x3060 */
};

#endif
