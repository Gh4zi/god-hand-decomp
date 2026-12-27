/* The game of black jack in the casino; only what the room uses so far. */
#ifndef BLACKJACK_H
#define BLACKJACK_H

#include "cIDBase.h"
#include "CustomIDWork.h"
#include "types.h"
#include "vec.h"

/* What of the game stands on the screen: the buttons, the numbers and the results. GUESS: all names but Move, Trans and SetDefaultDisp */
class BlackJackId {
public:
    enum {
        ID_DATA_NO = 19, /* eIdData of the file */
        WORK_NUM = 45,
        WORK_ALL = WORK_NUM, /* SetDisp: all but the first */
        MOVE_FRAMES = 10,
        RESULT_FRAMES = 20
    };

    /* m_Work */
    enum {
        WORK_BET_NAME = 1,
        WORK_BET_NO = 2,
        WORK_GOLD_NAME = 3,
        WORK_GOLD_NO = 4,
        WORK_STAND_LIGHT = 5,
        WORK_STAND = 6,
        WORK_HIT_LIGHT = 7,
        WORK_HIT = 8,
        WORK_MAX_BET_LIGHT = 9,
        WORK_MAX_BET = 10,
        WORK_BET_LIGHT = 11,
        WORK_BET = 12,
        WORK_DEAL_LIGHT = 13,
        WORK_DEAL = 14,
        WORK_DEAL_OFF = 15,
        WORK_DOUBLE_LIGHT = 16,
        WORK_DOUBLE = 17,
        WORK_DOUBLE_OFF = 18,
        WORK_WIN = 20,
        WORK_LOSE = 21,
        WORK_DRAW = 22,
        WORK_BLACK_JACK = 23,
        WORK_FIVE_CARD = 24,
        WORK_DEALER_POINT_NAME = 26,
        WORK_DEALER_POINT = 27,
        WORK_PLAYER_POINT_NAME = 28,
        WORK_PLAYER_POINT = 29,
        WORK_FILTER = 30, /* darkens the table under a result */
        WORK_DEALER_BUST = 31,
        WORK_PLAYER_BUST = 32,
        WORK_EXIT_LIGHT = 33,
        WORK_EXIT = 34,
        WORK_BET_OFF = 35,
        WORK_MAX_BET_OFF = 36,
        WORK_DEALER_BLACK_JACK = 37, /* these have two parts each */
        WORK_DEALER_FIVE_CARD = 39,
        WORK_PLAYER_BLACK_JACK = 41,
        WORK_PLAYER_FIVE_CARD = 43
    };

    /* a button */
    enum {
        STATE_LIGHT, /* the cursor is on it */
        STATE_ON,
        STATE_OFF    /* it cannot be chosen */
    };

    /* the way of a button or a result over the screen */
    enum {
        MOVE_OUT,
        MOVE_STAY,
        MOVE_IN,
        MOVE_AWAY,
        MOVE_IN_OFF,          /* a button that cannot be chosen */
        MOVE_FADE = MOVE_IN_OFF /* a result appears where it stands */
    };

    /* SetFilter */
    enum {
        FILTER_OFF,
        FILTER_IN,
        FILTER_AWAY
    };

    enum {
        LAYER_FRONT = 3 /* in front of WORK_FILTER */
    };

    BlackJackId();
    void Initialize();
    void Release();
    void Move();
    void Trans();
    void SetDisp(int no, bool isDisp);
    void SetDefaultDisp();
    void SetBetState(u8 state);
    void SetMaxBetState(u8 state);
    void SetDealState(u8 state);
    void SetExitDisp(bool isLight);
    void SetHitDisp(bool isLight);
    void SetStandDisp(bool isLight);
    void SetDoubleState(u8 state);
    void SetBet(int bet);
    void SetGold(int gold);
    void SetBetBlink(bool isBlink);
    void SetMaxBetBlink(bool isBlink);
    void SetDealBlink(bool isBlink);
    void SetExitBlink(bool isBlink);
    void SetHitBlink(bool isBlink);
    void SetStandBlink(bool isBlink);
    void SetDoubleBlink(bool isBlink);
    void SetBetMove(u16 move);
    void SetMaxBetMove(u16 move);
    void SetDealMove(u16 move);
    void SetExitMove(u16 move);
    void SetHitMove(u16 move);
    void SetStandMove(u16 move);
    void SetDoubleMove(u16 move);
    void SetWinMove(u16 move);
    void SetLoseMove(u16 move);
    void SetDrawMove(u16 move);
    void SetBlackJackMove(u16 move);
    void SetFiveCardMove(u16 move);
    void SetPlayerPointDisp(bool isDisp);
    void SetDealerPointDisp(bool isDisp);
    void SetDealerPoint(int point);
    void SetPlayerPoint(int point);
    void SetFilter(u8 state);
    void SetPlayerBustDisp(bool isDisp);
    void SetPlayerBlackJackDisp(bool isDisp);
    void SetPlayerFiveCardDisp(bool isDisp);
    void SetDealerBustDisp(bool isDisp);
    void SetDealerBlackJackDisp(bool isDisp);
    void SetDealerFiveCardDisp(bool isDisp);
    void SetBetFront(bool isFront);
    void SetGoldFront(bool isFront);

    int field_0x0000;              /* 0x0000 */
    cIDBase m_Id;                  /* 0x0010 */
    CustomIDWork m_Work[WORK_NUM]; /* 0x0060 */
    /* size 0x1630 */
};

class BlackJack : public BlackJackId {
public:
    /* the numbers of the bits in m_Flag */
    enum {
        FLAG_END = 0 /* the player has left the table */
    };

    /* the four tables, in the order in which they stand in the room */
    enum eBlackJackType {
        BLACK_JACK_TYPE_0,
        BLACK_JACK_TYPE_1,
        BLACK_JACK_TYPE_2,
        BLACK_JACK_TYPE_3
    };

    BlackJack();
    void Initialize(eBlackJackType type);
    void Release();
    void Main();
    void SetBlackJackCamera(cVec pos, cVec at);
    void ClearBlackJackCamera();

    int m_Type;              /* 0x1630 eBlackJackType */
    u8 field_0x1634[0x1CC];  /* 0x1634 */
    u32 m_Flag;              /* 0x1800 */
    u8 field_0x1804[0x3C];   /* 0x1804 */
    /* size 0x1840 */
};

#endif
