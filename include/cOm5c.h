/* An object with up to seven arms (cOm59). */
#ifndef COM5C_H
#define COM5C_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cOm59;

class cOm5c : public cOmBase {
public:
    cOm5c();
    virtual ~cOm5c();
    virtual int Initialize();
    virtual void Move();
    void setArm(u32, cOm59 *, cVec, cVec);

    int field_0x600;       /* 0x600 ? */
    cOm59 *field_0x604[7]; /* 0x604 ? */
    int field_0x620;       /* 0x620 ? */
    u8 field_0x624[0xC];   /* 0x624 */
    /* size 0x630 or more */
};

#endif
