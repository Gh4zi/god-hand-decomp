#ifndef CBOUNDINGBOX_H
#define CBOUNDINGBOX_H

#include "types.h"

class cMatrix;
class cVec;

class cBoundingBox {
public:
    cBoundingBox();
    ~cBoundingBox();
    void set(f32 minX, f32 maxX, f32 minY, f32 maxY, f32 minZ, f32 maxZ);
    void add(const cBoundingBox &box); /* so that box is in it too. GUESS: the names of these two */
    int isInView(const cMatrix &mtx) const;
    int isHitLine(const cMatrix &mtx, const cVec *pLine, int num) const; /* does one of the lines go through it? two points each. GUESS: the name */

    f32 m_Center[3]; /* 0x00 */
    f32 m_Half[3];   /* 0x0C from the center to a side */
    /* size 0x18 */
};

#endif
