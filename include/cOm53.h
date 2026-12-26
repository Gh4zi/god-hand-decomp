/* A lift: enemies get on and off, it waits and rises. */
#ifndef COM53_H
#define COM53_H

#include "types.h"
#include "cOmBase.h"

class cOm53 : public cOmBase {
public:
    cOm53();
    virtual ~cOm53();
    virtual int Initialize();
    virtual void Move();
    int setGetOnEm(u32);
    int setGetOffEm(u32);
    void setRiseWaitTime(u32);
    void setDownPos(f32);

    u8 field_0x600[16];  /* 0x600 */
    u8 field_0x610;      /* 0x610 */
    u8 field_0x611;      /* 0x611 ? */
    u8 field_0x612;      /* 0x612 */
    u8 field_0x613;      /* 0x613 ? */
    u8 field_0x614;      /* 0x614 ? */
    u8 field_0x615;      /* 0x615 */
    u8 field_0x616[0xA]; /* 0x616 */
    f32 downPos;         /* 0x620 ? */
    u8 field_0x624[0x4]; /* 0x624 */
    u32 riseWaitTime;    /* 0x628 ? */
    u8 field_0x62c[0x4]; /* 0x62C */
    /* size 0x630 */
};

#endif
