/* An object. */
#ifndef COM51_H
#define COM51_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cMatrix;

class cOm51 : public cOmBase {
public:
    cOm51();
    virtual ~cOm51();
    virtual int Initialize();
    virtual void Move();

    u8 field_0x600[0x4];  /* 0x600 */
    u8 field_0x604;       /* 0x604 */
    u8 field_0x605;       /* 0x605 ? */
    u8 field_0x606;       /* 0x606 ? */
    u8 field_0x607[0x1];  /* 0x607 */
    int field_0x608;      /* 0x608 */
    u8 field_0x60c[0x4];  /* 0x60C */
    cVec field_0x610;      /* 0x610 ? */
    cVec field_0x620;      /* 0x620 ? */
    cVec field_0x630;      /* 0x630 ? */
    cVec field_0x640;      /* 0x640 */
    cVec field_0x650;      /* 0x650 */
    cVec field_0x660;      /* 0x660 */
    cVec field_0x670;      /* 0x670 */
    cMatrix *field_0x680; /* 0x680 ? */
    u8 field_0x684[0x4];  /* 0x684 */
    f32 field_0x688;      /* 0x688 ? */
    /* size 0x690 */
};

#endif
