/* An object of the cockpit (GUESS: from its name). */
#ifndef OBJCOCK_H
#define OBJCOCK_H

#include "types.h"
#include "cObjBase.h"

class objCock : public cObjBase {
public:
    objCock();
    virtual ~objCock();
    virtual int Initialize();
    virtual void Move();
    virtual bool isClip() const;

    int field_0x4d0;     /* 0x4D0 */
    int field_0x4d4;     /* 0x4D4 ? */
    u16 field_0x4d8;     /* 0x4D8 ? */
    u8 field_0x4da[0x6]; /* 0x4DA */
    /* size 0x4E0 */
};

#endif
