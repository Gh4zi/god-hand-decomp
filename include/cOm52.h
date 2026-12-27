/* A band between two posts that gives way when the player or an enemy runs into it. GUESS: what it is */
#ifndef COM52_H
#define COM52_H

#include "types.h"
#include "cOmBase.h"

class cOm52 : public cOmBase {
public:
    enum {
        POINT_NUM = 33 /* with the two ends, which do not move */
    };

    /* values of m_Rno0 */
    enum {
        R0_WAIT = 0,
        R0_DIE = 1
    };

    cOm52();
    virtual ~cOm52();
    virtual int Initialize();
    virtual void Move();
    /* GUESS: the names of the functions and members */
    void R0_wait();
    void R0_die();
    void movePoints();
    void resetPoints();
    void pushPoints(const cVec &pos, f32 radius); /* somebody stands at pos */

    cMatrix m_InvMtx;        /* 0x600 */
    f32 m_Speed[POINT_NUM];  /* 0x640 */
    f32 m_PosZ[POINT_NUM];   /* 0x6C4 */
    u8 m_IsFix[POINT_NUM];   /* 0x748 */
    /* size 0x770 */
};

#endif
