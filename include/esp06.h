#ifndef ESP06_H
#define ESP06_H

#include "types.h"
#include "espWork.h"

struct tagEFF_PARAM;

class esp06 : public espBase
{
public:
    esp06();
    virtual ~esp06();
    virtual int setup(tagEFF_PARAM *);
    virtual void update();
    virtual void Trans();

    int field_0x2b0; /* 0x2B0 */
    f32 field_0x2b4; /* 0x2B4 ? */
    f32 field_0x2b8; /* 0x2B8 ? */
    int field_0x2bc; /* 0x2BC */
    /* size 0x2C0 or more */
};

#endif
