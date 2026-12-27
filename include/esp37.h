#ifndef ESP37_H
#define ESP37_H

#include "types.h"
#include "espStrip.h"

struct tagEFF_PARAM;

class esp37 : public espStrip
{
public:
    esp37();
    virtual ~esp37();
    virtual int setup(tagEFF_PARAM *);
    virtual void update();
    virtual void Trans();

    f32 field_0x2f0;       /* 0x2F0 */
    f32 field_0x2f4;       /* 0x2F4 */
    f32 field_0x2f8;       /* 0x2F8 */
    f32 field_0x2fc;       /* 0x2FC */
    int field_0x300;       /* 0x300 */
    int field_0x304;       /* 0x304 */
    int field_0x308;       /* 0x308 ? */
    int field_0x30c;       /* 0x30C */
    int field_0x310;       /* 0x310 */
    s8 field_0x314;        /* 0x314 */
    u8 field_0x315;        /* 0x315 ? */
    u8 field_0x316[0x2];   /* 0x316 */
    u8 field_0x318;        /* 0x318 ? */
    u8 field_0x319;        /* 0x319 */
    u8 field_0x31a;        /* 0x31A ? */
    u8 field_0x31b;        /* 0x31B */
    u8 field_0x31c[0x4];   /* 0x31C */
    cVec field_0x320[2];   /* 0x320 */
    cVec field_0x340;      /* 0x340 */
    cVec field_0x350;      /* 0x350 */
    void *field_0x360;     /* 0x360 the five are memory of its own */
    void *field_0x364;     /* 0x364 */
    void *field_0x368;     /* 0x368 */
    void *field_0x36c;     /* 0x36C */
    void *field_0x370;     /* 0x370 */
    /* size 0x380 or more */
};

#endif
