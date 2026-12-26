/* The sub screen where the blows of the player are chosen. */
#ifndef CSUBSCRWAZA_H
#define CSUBSCRWAZA_H

#include "cSubScrBase.h"
#include "cCamera.h"
#include "pl00.h"

class cSubScrWaza : public cSubScrBase {
public:
    enum {
        WORK_KIND_BACK = 41, /* places in m_pWork */
        WORK_KIND = 43,
        WORK_NUM = 59,
        LIST_NUM = 39,
        KIND_NUM = 2,
        POWER_NUM = 5,
        ID_DATA_WAZA = 5
    };

    virtual void init();
    virtual void open();
    virtual void close();
    virtual void move();
    virtual void control();
    virtual void trans();

    void setNext();
    void setSkillKind(u16 skill);

    cIDWork *m_pWork[59];         /* 0x080 */
    cIDBase m_ListId;             /* 0x170 */
    cIDWork *m_pListWork[39];     /* 0x1C0 */
    s8 m_Select;                  /* 0x25C */
    s8 m_ComboST;                 /* 0x25D */
    s16 m_Top;                    /* 0x25E */
    s16 m_Line;                   /* 0x260 */
    s8 m_Answer;                  /* 0x262 */
    pl00 *m_pPl;                  /* 0x264 */
    cVec m_PlPos;                 /* 0x270 where the player stood before */
    cCamera *m_pCam;              /* 0x280 */
    s8 m_Page;                    /* 0x284 */
    cIDBase m_PowerId;            /* 0x290 */
    s16 m_PowerTime[5];           /* 0x2E0 the numbers of the damage that rise */
    int m_Power[5];               /* 0x2EC */
    s16 m_SkillNo;                /* 0x300 the blow that he shows */
    u16 m_PlFlagOld;              /* 0x302 */
    u16 m_PowerNo;                /* 0x304 */
    u32 m_Push;                   /* 0x308 */
    /* size 0x310 */
};

#endif
