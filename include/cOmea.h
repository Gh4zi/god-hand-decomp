/* It looks for the treasure boxes. */
#ifndef COMEA_H
#define COMEA_H

#include "types.h"
#include "cOmBase.h"

class cOmea : public cOmBase {
public:
    cOmea();
    virtual ~cOmea();
    virtual int Initialize();
    virtual void Move();
    void ChkTreasureBox();

    u32 field_0x600;     /* 0x600 */
    int field_0x604;     /* 0x604 ? */
    u8 field_0x608[0x8]; /* 0x608 */
    /* size 0x610 or more */
};

#endif
