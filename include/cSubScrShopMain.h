/* The shop. */
#ifndef CSUBSCRSHOPMAIN_H
#define CSUBSCRSHOPMAIN_H

#include "cSubScrBase.h"
#include "cCamera.h"
#include "pl00.h"

class cSubScrShopMain : public cSubScrBase {
public:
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
    void controlList(int num); /* num: the lines of the list */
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
    u16 m_PowerTime[5];           /* 0x260 the numbers of the damage that rise */
    int m_Power[5];               /* 0x26C */
    u16 m_PlFlagOld;              /* 0x280 */
    u16 m_PowerNo;                /* 0x282 */
    u8 field_0x284[2];            /* 0x284 */
    u8 m_Bought;                  /* 0x286 */
    /* size 0x290 */
};

/* what the shop sells. GUESS: the names of the types, of the tables and of their members */
struct SHOP_ITEM {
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
    u16 m_NameNo; /* 0x04 */
    u32 m_HelpNo; /* 0x08 */
    int m_Price;  /* 0x0C */
    s8 m_Stage;   /* 0x10 -1: always */
    s8 m_Kind;    /* 0x11 */
    /* size 0x14 */
};
extern const SHOP_ITEM ShopItemTbl[18];
extern const SHOP_COMMAND ShopCommandTbl[31];

#endif
