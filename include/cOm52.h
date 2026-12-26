/* An object. */
#ifndef COM52_H
#define COM52_H

#include "types.h"
#include "cOmBase.h"

class cOm52 : public cOmBase {
public:
    cOm52();
    virtual ~cOm52();
    virtual int Initialize();
    virtual void Move();

    u8 field_0x600[0x170]; /* 0x600 */
    /* size 0x770 */
};

#endif
