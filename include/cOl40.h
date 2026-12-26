/* An object of a room that has vitality and can be destroyed. */
#ifndef COL40_H
#define COL40_H

#include "types.h"
#include "cObjBase.h"
#include "cOmBase.h"
#include "vec.h"

class cDamageTake;
class cMatrix;

class cOl40 : public cOmBase {
public:
    cOl40();
    virtual ~cOl40();
    virtual int Initialize();
    virtual void Move();
    int isDead();
    void setVitalMax(int);
    virtual void Trans_Extra();

    cDamageTake *field_0x600; /* 0x600 */
    int field_0x604;          /* 0x604 */
    int field_0x608;          /* 0x608 ? */
    void *field_0x60c;        /* 0x60C ? */
    int field_0x610;          /* 0x610 ? */
    void *field_0x614;        /* 0x614 ? */
    void *field_0x618;        /* 0x618 ? */
    u16 field_0x61c;          /* 0x61C */
    s16 field_0x61e;          /* 0x61E */
    s16 field_0x620;          /* 0x620 */
    s16 field_0x622;          /* 0x622 */
    s16 field_0x624;          /* 0x624 */
    s16 field_0x626;          /* 0x626 ? */
    s16 field_0x628;          /* 0x628 ? */
    u16 field_0x62a;          /* 0x62A ? */
    s16 field_0x62c;          /* 0x62C */
    s16 field_0x62e;          /* 0x62E */
    s16 field_0x630;          /* 0x630 */
    s16 field_0x632;          /* 0x632 */
    s16 field_0x634;          /* 0x634 ? */
    s16 field_0x636;          /* 0x636 ? */
    u8 field_0x638[0x4];      /* 0x638 */
    f32 field_0x63c;          /* 0x63C ? */
    f32 field_0x640[5];       /* 0x640 ? */
    u8 field_0x654;           /* 0x654 ? */
    u8 field_0x655;           /* 0x655 ? */
    u8 field_0x656;           /* 0x656 ? */
    u8 field_0x657;           /* 0x657 ? */
    u8 field_0x658;           /* 0x658 ? */
    u8 field_0x659;           /* 0x659 ? */
    u8 field_0x65a;           /* 0x65A ? */
    u8 dead;                  /* 0x65B */
    u8 field_0x65c;           /* 0x65C */
    u8 field_0x65d;           /* 0x65D */
    u8 field_0x65e;           /* 0x65E */
    u8 field_0x65f;           /* 0x65F */
    u8 field_0x660;           /* 0x660 */
    u8 field_0x661;           /* 0x661 */
    s16 field_0x662;          /* 0x662 ? */
    u8 field_0x664[0xC];      /* 0x664 */
    cVec field_0x670;          /* 0x670 */
    cVec field_0x680;          /* 0x680 */
    cVec field_0x690;          /* 0x690 */
    cVec field_0x6a0;          /* 0x6A0 */
    cVec field_0x6b0;          /* 0x6B0 */
    cMatrix *field_0x6c0;     /* 0x6C0 ? */
    u8 field_0x6c4[0x4];      /* 0x6C4 */
    f32 field_0x6c8;          /* 0x6C8 */
    u8 field_0x6cc[0x4];      /* 0x6CC */
    cVec field_0x6d0;          /* 0x6D0 ? */
    cVec field_0x6e0;          /* 0x6E0 ? */
    cVec field_0x6f0;          /* 0x6F0 ? */
    cVec field_0x700;          /* 0x700 ? */
    u8 field_0x710[1728];     /* 0x710 ?: 18 of 0x60 bytes, cVec first in each */
    u8 field_0xdd0[0x20];     /* 0xDD0 */
    cVec field_0xdf0;          /* 0xDF0 ? */
    cVec field_0xe00;          /* 0xE00 ? */
    f32 field_0xe10;          /* 0xE10 */
    f32 field_0xe14;          /* 0xE14 */
    f32 field_0xe18;          /* 0xE18 */
    f32 field_0xe1c;          /* 0xE1C */
    GP_KAGE_WORK field_0xe20; /* 0xE20 */
    u8 field_0x1570[0x750];   /* 0x1570 */
    /* size 0x1CC0 */
};

#endif
