/* Simple shapes against each other. GUESS: the names of this file but for SphereTriangle and SphereSquare */
#ifndef OBB_H
#define OBB_H

#include "types.h"
#include "vec.h"

/* a box that stands in any direction */
struct cObb {
    cVec m_Center; /* 0x00 */
    cMatrix m_Rot; /* 0x10 the rows are its three axes */
    cVec m_Half;   /* 0x50 from the center to the faces */
    /* size 0x60 */
};

bool ObbCheckObb(const cObb &a, const cObb &b, f32 *pDist); /* do they touch? pDist: how far the centers have to be apart */
void ObbGetNearestPos(const cVec &pos, const cObb &box, cVec &nearest); /* the point of the box that is nearest to pos */

void TriangleGetNearestPos(cVec &nearest, const cVec &pos, const cVec &a, const cVec &b, const cVec &c); /* the point of the triangle */
void LineGetNearestPos(const cVec &from1, const cVec &to1, const cVec &from2, const cVec &to2, cVec &nearest1, cVec &nearest2); /* where two lines come nearest to each other */

/* is pos, a point of its plane, inside of the shape? */
int isInsideTriangle(const cVec *pPos, const cVec &pos);
int isInsideSquare(const cVec *pPos, const cVec &pos);

/* 1: they touch; pHit and pNearest are the place. The corners of a square in the order of its edge */
int LinePlane(const cVec &from, const cVec &to, const cVec &normal, const cVec &pos, cVec *pHit); /* pos: a point of the plane */
int LineSphere(const cVec &from, const cVec &to, const cVec &pos, f32 radius, cVec *pHit); /* pHit: where the line goes in */
int LineTriangle(const cVec &from, const cVec &to, const cVec *pPos, cVec *pHit); /* only from its front */
int LineSquare(const cVec &from, const cVec &to, const cVec *pPos, const cVec &normal, cVec *pHit);
int SphereTriangle(const cVec &pos, f32 radius, const cVec &a, const cVec &b, const cVec &c, cVec *pNearest);
int SphereSquare(const cVec &pos, f32 radius, const cVec &a, const cVec &b, const cVec &c, const cVec &d, cVec *pNearest);

#endif
