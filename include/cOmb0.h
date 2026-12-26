/* A big ball that rolls when it is hit, and falls into a hole of the room (r505). */
#ifndef COMB0_H
#define COMB0_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cDamageUnit;

class cOmb0 : public cOmBase {
public:
    cOmb0();
    virtual ~cOmb0();
    virtual int Initialize();
    virtual void Move();
    void SetCollision();
    void ReleaseCollision();

    cDamageUnit *m_pDamage; /* 0x600 */
    u8 field_0x604[0xC];    /* 0x604 */
    cVec m_Speed;           /* 0x610 */
    f32 field_0x620;        /* 0x620 ? */
    int field_0x624;        /* 0x624 ? */
    f32 field_0x628;        /* 0x628 ? */
    u8 field_0x62c;         /* 0x62C ? */
    u8 field_0x62d;         /* 0x62D ? */
    u8 field_0x62e[0x12];   /* 0x62E */
    /* size 0x640 */
};

#endif
