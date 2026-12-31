/* The shop. */
#ifndef CSUBSCRSHOPMAIN_H
#define CSUBSCRSHOPMAIN_H

#include "cSubScrBase.h"
#include "cCamera.h"
#include "pl00.h"

class cSubScrShopMain : public cSubScrBase {
public:
    /* cSubScr::m_ShopNo */
    enum {
        SHOP_BUY = 0,
        SHOP_SELL = 1
    };
    /* m_Cursor */
    enum {
        STEP_START = 0,
        STEP_MENU = 1,
        STEP_LIST_IN = 2,
        STEP_SKILL = 3,
        STEP_COMMAND = 4,
        STEP_ITEM = 5,
        STEP_LIST_OUT = 6,
        STEP_END = 7
    };
    /* m_Cursor2 */
    enum {
        LIST_STEP_START = 0,
        LIST_STEP_LIST = 1,
        LIST_STEP_ANSWER = 2, /* yes or no */
        LIST_STEP_EQUIP = 3,  /* use what was bought now? */
        LIST_STEP_END = 4
    };
    /* m_Menu; who sells has only the first line and the way out */
    enum {
        MENU_SKILL = 0,
        MENU_COMMAND = 1, /* the blows of the god reel */
        MENU_ITEM = 2,
        MENU_EXIT = 3,
        MENU_NUM = 4
    };
    /* bits of m_Bought */
    enum {
        BOUGHT_SKILL = 1,
        BOUGHT_COMMAND = 2
    };
    /* places in m_pWork */
    enum {
        WORK_TITLE_SELL = 0,
        WORK_TITLE_BUY = 1,
        WORK_MENU_CURSOR = 2,
        WORK_HELP = 3, /* a text and its shadow */
        WORK_ANSWER_CURSOR = 5,
        WORK_ANSWER = 6, /* yes and no, each with its shadow */
        WORK_GOLD = 10,
        WORK_MENU_SELL = 11, /* covers the lines that are missing */
        WORK_PICTURE = 12,
        WORK_PICTURE_REEL = 13,
        WORK_PICTURE_BACK = 14,
        WORK_KIND = 15,
        WORK_KIND_SHADOW = 17,
        WORK_KIND_BACK = 41, /* there is none here, only in cSubScrWaza */
        WORK_NUM = 19
    };
    /* places in m_pListWork */
    enum {
        LIST_ALL = 0, /* all others hang on it */
        LIST_CURSOR = 1,
        LIST_TITLE = 2, /* for each menu */
        /* for each line */
        LIST_NAME = 5,
        LIST_PRICE = 11,
        LIST_HAVE = 17,
        LIST_SLIDER = 23,
        LIST_NO = 24,
        LIST_PL = 30, /* the frame around the player */
        LIST_NEW = 31,
        LIST_NUM = 37
    };
    enum {
        LINE_NUM = 6,
        KIND_NUM = 2,
        POWER_NUM = 5,
        POWER_TIME = 20,
        LIST_MOVE = 350, /* how far the list goes out of the picture */
        LIST_SPEED = 100,
        ID_DATA_SHOP = 10,
        HIDE_NO = 27,   /* number of the bit cIDWork::HIDE */
        WORK_NO_JP = 2, /* GUESS: number of a bit of cIDWork::m_Flag that only the Japanese text gets */
        SHOP_ITEM_NUM = 18,
        SHOP_COMMAND_NUM = 31
    };

    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    void moveCursor();
    void moveSkill();
    void moveCommand();
    void moveItem();
    void controlList(u32 num); /* num: the lines of the list */
    void controlSkill();
    void controlCommand();
    void controlItem();
    void setSkillKind(u16 no); /* no: a place in the list of the blows */

    cIDWork *m_pWork[19];         /* 0x080 */
    cIDBase m_ListId;             /* 0x0D0 */
    cIDWork *m_pListWork[37];     /* 0x120 */
    s8 m_Menu;                    /* 0x1B4 */
    int m_LineNo[6];              /* 0x1B8 what stands in the lines */
    s16 m_Top;                    /* 0x1D0 the first line that is seen */
    s16 m_Line;                   /* 0x1D2 the cursor, from the first line that is seen */
    s8 m_Answer;                  /* 0x1D4 0: yes, 1: no */
    pl00 *m_pPl;                  /* 0x1D8 */
    cObjBase *m_pJacket;          /* 0x1DC */
    cCamera *m_pCam;              /* 0x1E0 */
    cVec m_PlPos;                 /* 0x1F0 where the player stood before */
    s16 m_SkillNo;                /* 0x200 the blow that he shows */
    s16 m_CommandNum;             /* 0x202 */
    s16 m_ItemNum;                /* 0x204 */
    cIDBase m_PowerId;            /* 0x210 */
    s16 m_PowerTime[5];           /* 0x260 the numbers of the damage that rise */
    int m_Power[5];               /* 0x26C */
    u16 m_PlFlagOld;              /* 0x280 */
    u16 m_PowerNo;                /* 0x282 */
    u8 field_0x284[2];            /* 0x284 */
    u8 m_Bought;                  /* 0x286 */
    /* size 0x290 */
};

/* what the shop sells. GUESS: the names of the types, of the tables and of their members */
struct SHOP_ITEM {
    enum {
        NO_NONE = 34,
        NEED_NONE = 33
    };

    bool isNeed() const { return m_NeedNo != NEED_NONE; }

    int m_No;         /* 0x00 */
    int m_NeedNo;     /* 0x04 the player must have this one before; 33: none */
    u32 m_NameNo;     /* 0x08 */
    u32 m_HelpNo;     /* 0x0C */
    int m_Price;      /* 0x10 */
    int m_Difficulty; /* 0x14 not above this one */
    u8 m_Num;         /* 0x18 */
    s8 m_Stage;       /* 0x19 */
    /* size 0x1C */
};
struct SHOP_COMMAND {
    int m_No;     /* 0x00 eCommandNo */
    u32 m_NameNo; /* 0x04 */
    u32 m_HelpNo; /* 0x08 */
    int m_Price;  /* 0x0C */
    s8 m_Stage;   /* 0x10 -1: always */
    s8 m_Kind;    /* 0x11 */
    /* size 0x14 */
};
extern const SHOP_ITEM ShopItemTbl[18];
extern const SHOP_COMMAND ShopCommandTbl[31];

#endif
