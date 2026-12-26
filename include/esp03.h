#ifndef ESP03_H
#define ESP03_H

#include "types.h"
#include "espStrip.h"

class cObjBase;
struct tagEFF_PARAM;

class esp03 : public espStrip
{
public:
    esp03();
    virtual ~esp03();
    virtual int setup(tagEFF_PARAM *);
    virtual void update();
    virtual void Trans();

    f32 field_0x2f0;       /* 0x2F0 ? */
    f32 field_0x2f4;       /* 0x2F4 ? */
    int field_0x2f8;       /* 0x2F8 */
    int field_0x2fc;       /* 0x2FC */
    int field_0x300;       /* 0x300 ? */
    int field_0x304;       /* 0x304 */
    int field_0x308;       /* 0x308 */
    cObjBase *field_0x30c; /* 0x30C ? */
    int field_0x310;       /* 0x310 ? */
    int field_0x314;       /* 0x314 */
    int field_0x318;       /* 0x318 ? */
    int field_0x31c;       /* 0x31C */
    int field_0x320;       /* 0x320 */
    cObjBase *field_0x324; /* 0x324 ? */
    u8 field_0x328;        /* 0x328 ? */
    u8 field_0x329[0x3];   /* 0x329 */
    int field_0x32c;       /* 0x32C */
    void *field_0x330;     /* 0x330 ? */
    void *field_0x334;     /* 0x334 ? */
    void *field_0x338;     /* 0x338 ? */
    void *field_0x33c;     /* 0x33C ? */
    /* size 0x340 or more */
};

#endif
