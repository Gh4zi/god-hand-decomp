/* A statue of stone that slides when it is hit. */
#ifndef COM5E_H
#define COM5E_H

#include "cOmBase.h"
#include "vec.h"

class cDamageGive;
class cDamageUnit;

class cOm5e : public cOmBase {
public:
    cOm5e();
    virtual ~cOm5e();
    virtual int Initialize();
    virtual void Move();
    void setStop(); /* it cannot be moved any more */

    cDamageUnit *m_pDamageTake; /* 0x600 */
    cDamageGive *m_pDamageGive; /* 0x604 */
    u8 field_0x608[0x8];        /* 0x608 */
    cVec m_Speed;               /* 0x610 */
    s16 field_0x620;            /* 0x620 */
    s16 m_EffTimer;             /* 0x622 frames until the next dust */
    u8 m_IsAir;                 /* 0x624 GUESS: the name; a blow threw it up and it is not down again */
    u8 m_IsMove;                /* 0x625 GUESS: the name; it slides */
    /* size 0x630 */
};

#endif
