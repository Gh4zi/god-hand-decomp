/* An enemy of the last group. Its members are only what the code shows. */
#ifndef CEMA6_H
#define CEMA6_H

#include "types.h"
#include "cEmBase.h"
#include "cObjBase.h"
#include "emCloth.h"
#include "vec.h"

class cEm53;
class cEm57;
class cOmWeapon;
class pl01;

class cEma6 : public cEmBase {
public:
    cEma6();
    virtual ~cEma6();
    virtual int vfunc_19(int, int);
    virtual void Release();
    virtual void Move();
    virtual bool isClip() const;
    virtual void vfunc_20();

    GP_KAGE_WORK field_0x670; /* 0x670 */
    u8 field_0xdc0[0x750];    /* 0xDC0 */
    int field_0x1510;         /* 0x1510 ? */
    u8 field_0x1514[0xC];     /* 0x1514 */
    cVec field_0x1520;         /* 0x1520 ? */
    f32 field_0x1530;         /* 0x1530 ? */
    int field_0x1534;         /* 0x1534 */
    int field_0x1538;         /* 0x1538 ? */
    int field_0x153c;         /* 0x153C */
    u8 field_0x1540;          /* 0x1540 */
    u8 field_0x1541;          /* 0x1541 ? */
    u8 field_0x1542[0xE];     /* 0x1542 */
    void *field_0x1550;       /* 0x1550 */
    void *field_0x1554;       /* 0x1554 */
    void *field_0x1558;       /* 0x1558 */
    void *field_0x155c;       /* 0x155C */
    void *field_0x1560;       /* 0x1560 */
    void *field_0x1564;       /* 0x1564 */
    void *field_0x1568;       /* 0x1568 */
    void *field_0x156c;       /* 0x156C */
    int field_0x1570;         /* 0x1570 ? */
    int field_0x1574;         /* 0x1574 ? */
    int field_0x1578;         /* 0x1578 ? */
    u8 field_0x157c[0x4];     /* 0x157C */
    int field_0x1580;         /* 0x1580 ? */
    int field_0x1584;         /* 0x1584 ? */
    u8 field_0x1588[0x8];     /* 0x1588 */
    cVec field_0x1590;         /* 0x1590 ? */
    f32 field_0x15a0;         /* 0x15A0 ? */
    u8 field_0x15a4[0xC];     /* 0x15A4 */
    CLOTH_INFO field_0x15b0;  /* 0x15B0 */
    PEN_INFO *field_0x1630;   /* 0x1630 */
    cOmWeapon *field_0x1634;  /* 0x1634 ? */
    int field_0x1638;         /* 0x1638 ? */
    int field_0x163c;         /* 0x163C ? */
    int field_0x1640;         /* 0x1640 ? */
    int field_0x1644;         /* 0x1644 ? */
    cOmWeapon *field_0x1648;  /* 0x1648 ? */
    int field_0x164c;         /* 0x164C ? */
    cEm53 *field_0x1650;      /* 0x1650 ? */
    cEm57 *field_0x1654;      /* 0x1654 ? */
    pl01 *field_0x1658;       /* 0x1658 ? */
    /* size 0x1660 */
};

#endif
