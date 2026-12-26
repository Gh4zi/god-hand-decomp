/* Rotations. */
#ifndef QUATERNION_H
#define QUATERNION_H

#include "types.h"
#include "vec.h"

class Quaternion {
public:
    Quaternion() {}
    Quaternion(f32 vx, f32 vy, f32 vz, f32 vw) {
        x = vx;
        y = vy;
        z = vz;
        w = vw;
    }
    Quaternion(const cVec &axis, f32 ang) { SetRotationAxis(axis, ang); }

    void set(f32 vx, f32 vy, f32 vz) {
        x = vx;
        y = vy;
        z = vz;
    }
    /* GUESS: the operators; the game only shows their code */
    Quaternion &operator=(const Quaternion &o) {
        x = o.x;
        y = o.y;
        z = o.z;
        w = o.w;
        return *this;
    }
    Quaternion operator-(const Quaternion &o) const {
        return Quaternion(x - o.x, y - o.y, z - o.z, w - o.w);
    }

    operator f32 *() { return &x; }
    operator const f32 *() const { return &x; }

    void SetRotationAxis(const cVec &axis, f32 ang);
    void AddRotationAxis(const cVec &axis, f32 ang);
    void GetEulerXYZ(cVec &rot) const;
    void SetEulerXYZ(const cVec &rot);
    void SetVectorRotation(const cVec &from, const cVec &to);
    void SetCoordinateRotationZ(const cVec &, const cVec &);
    void SetRotationMatrix(const cMatrix &mtx); /* GUESS: the name */

    f32 x; /* 0x0 */
    f32 y; /* 0x4 */
    f32 z; /* 0x8 */
    f32 w; /* 0xC */
} __attribute__((aligned(16)));

#endif
