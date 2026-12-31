#ifndef COL0C_H
#define COL0C_H

#include "types.h"
#include "Cloth.h"
#include "cOmBase.h"

/* A flag. */
class cOl0c : public cOmBase {
public:
    enum {
        GRID_X = 5, /* points in a row */
        GRID_Y = 7, /* and in a column */
        STEP_X = 1, /* every so many columns have joints of the model, the others stand between them */
        STEP_Y = 1, /* the same for the rows */
        POINT_NUM = GRID_X * GRID_Y,
        SPRING_NUM = 106
    };

    cOl0c();
    virtual ~cOl0c();
    virtual int Initialize();
    virtual void Move();
    void R0_wait();
    void R0_die();
    void SetInitialPosition(const cVec &pos, const cVec &rot);
    virtual void setPos(const cVec &pos);
    virtual void setRot(const cVec &rot);

    static const u8 ColumnParts[5]; /* the first joint of each column that has joints */
    static const f32 ClothMass;     /* of the whole cloth */
    static const u32 ClothMassSum;  /* the sum of all m_Mass in PointData */
    static const CLOTH_POINT_DATA PointData[POINT_NUM];
    static const CLOTH_SPRING_DATA SpringData[SPRING_NUM];

    CLOTH_POINT m_Point[POINT_NUM];    /* 0x0600 */
    CLOTH_SPRING m_Spring[SPRING_NUM]; /* 0x10F0 */
    Cloth m_Cloth;                     /* 0x1AE0 */
    /* size 0x2B10 */
};

#endif
