/* Bends the arms and legs so that a hand or a foot reaches its place. */
#ifndef IK_H
#define IK_H

#include "types.h"
#include "vec.h"

class cObjBase;
struct MOTION_DATA;

class IK {
public:
    void InverseKinematics(cObjBase *obj);

    void setMotion(cObjBase *obj, MOTION_DATA *motion); /* GUESS: the name */

    int field_0x00; /* 0x0 ? */
    /* size 0x4 */
};

#endif
