/* A platform that floats between two places; only what other files use so far. */
#ifndef COL21_H
#define COL21_H

#include "types.h"
#include "cOmBase.h"
#include "vec.h"

class cOl21 : public cOmBase {
public:
    cOl21();
    virtual ~cOl21();
    virtual int Initialize();
    virtual void Move();
    void initMove(const cVec &from, const cVec &to, f32 time);
    void setCollisionActive(bool on, f32 time);

    u8 field_0x600[0x80]; /* 0x600 */
    /* size 0x680 */
};

#endif
