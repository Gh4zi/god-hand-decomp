/* An object of a room that opens, closes and burns. */
#ifndef COL2B_H
#define COL2B_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cOl2b : public cOmBase {
public:
    cOl2b();
    virtual ~cOl2b();
    virtual int Initialize();
    virtual void Move();
    void setOpen();
    void setClose();
    void setInit();
    void setOpenFix();
    void setCloseFix();
    void setInitFix();
    void setFire();
    void clearFire();
    int getState();
    int isActive();

    u8 field_0x600;        /* 0x600 ? */
    u8 field_0x601;        /* 0x601 ? */
    u8 field_0x602;        /* 0x602 ? */
    u8 field_0x603[0x1];   /* 0x603 */
    int field_0x604;       /* 0x604 ? */
    int field_0x608;       /* 0x608 ? */
    int field_0x60c;       /* 0x60C ? */
    int field_0x610[8];    /* 0x610 ? */
    int field_0x630;       /* 0x630 ? */
    int field_0x634;       /* 0x634 ? */
    int field_0x638;       /* 0x638 ? */
    int field_0x63c;       /* 0x63C ? */
    u8 field_0x640[0x10];  /* 0x640 */
    cVec field_0x650;       /* 0x650 ? */
    cVec field_0x660;       /* 0x660 ? */
    cVec field_0x670;       /* 0x670 ? */
    cVec field_0x680;       /* 0x680 ? */
    cVec field_0x690;       /* 0x690 ? */
    cVec field_0x6a0;       /* 0x6A0 ? */
    cVec field_0x6b0;       /* 0x6B0 ? */
    cVec field_0x6c0;       /* 0x6C0 ? */
    cVec field_0x6d0;       /* 0x6D0 ? */
    cVec field_0x6e0;       /* 0x6E0 ? */
    cVec field_0x6f0;       /* 0x6F0 ? */
    cVec field_0x700;       /* 0x700 ? */
    cVec field_0x710;       /* 0x710 ? */
    cVec field_0x720;       /* 0x720 ? */
    int field_0x730;       /* 0x730 ? */
    int field_0x734;       /* 0x734 ? */
    int field_0x738;       /* 0x738 ? */
    int field_0x73c;       /* 0x73C ? */
    u8 field_0x740[0x20];  /* 0x740 */
    u8 field_0x760;        /* 0x760 ? */
    u8 field_0x761;        /* 0x761 ? */
    u8 field_0x762;        /* 0x762 ? */
    u8 field_0x763[0x1];   /* 0x763 */
    int field_0x764;       /* 0x764 ? */
    int field_0x768;       /* 0x768 ? */
    int field_0x76c;       /* 0x76C ? */
    u8 field_0x770[0x20];  /* 0x770 */
    int field_0x790;       /* 0x790 ? */
    int field_0x794;       /* 0x794 ? */
    int field_0x798;       /* 0x798 ? */
    int field_0x79c;       /* 0x79C ? */
    u8 field_0x7a0[0x10];  /* 0x7A0 */
    cVec field_0x7b0;       /* 0x7B0 ? */
    cVec field_0x7c0;       /* 0x7C0 ? */
    cVec field_0x7d0;       /* 0x7D0 ? */
    cVec field_0x7e0;       /* 0x7E0 ? */
    cVec field_0x7f0;       /* 0x7F0 ? */
    cVec field_0x800;       /* 0x800 ? */
    cVec field_0x810;       /* 0x810 ? */
    cVec field_0x820;       /* 0x820 ? */
    cVec field_0x830;       /* 0x830 ? */
    cVec field_0x840;       /* 0x840 ? */
    cVec field_0x850;       /* 0x850 ? */
    cVec field_0x860;       /* 0x860 ? */
    cVec field_0x870;       /* 0x870 ? */
    cVec field_0x880;       /* 0x880 ? */
    int field_0x890;       /* 0x890 ? */
    int field_0x894;       /* 0x894 ? */
    int field_0x898;       /* 0x898 ? */
    int field_0x89c;       /* 0x89C ? */
    u8 field_0x8a0[0x184]; /* 0x8A0 */
    int state;             /* 0xA24 */
    u8 active;             /* 0xA28 */
    u8 field_0xa29;        /* 0xA29 */
    /* size 0xA30 */
};

#endif
