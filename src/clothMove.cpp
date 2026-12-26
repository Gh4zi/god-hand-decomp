/* The movement of hair and cloth: joints that hang from each other, swing, keep their distance and stay out of the body. */
#include "emCloth.h"
#include "cObj.h"
#include "fpu.h"
#include "include_asm.h"
#include "libvu0.h"
#include "mtx.h"

/* a shape of the body, as it stands in this frame.
   GUESS: the names of these two types and of their members */
struct CLOTH_HIT {
    int m_Type;       /* 0x00: CLOTH_COLLISION::m_Type */
    u8 field_0x04[0xC];
    f32 m_Mtx[4][4];  /* 0x10: of a capsule: from its first end, y along it */
    f32 m_MtxInv[4][4]; /* 0x50 */
    f32 m_Pos[4];     /* 0x90: the middle of a ball, the first end of a capsule */
    f32 m_PosEnd[4];  /* 0xA0 */
    f32 m_Radius;     /* 0xB0 */
    f32 m_Length;     /* 0xB4 */
    u8 field_0xb8[8];
};

struct CLOTH_HIT_LIST {
    u32 m_Num;        /* 0x00 */
    CLOTH_HIT *m_pHit; /* 0x04 */
};

extern "C" void func_0015AF30(cMatrix &mtx, const cVec &axis, const f32 *pos, f32 ang);
/* GUESS: the names of these two; the game only shows their code */
CLOTH_HIT_LIST *ClothMakeHitList(cObj *obj, CLOTH_COLLISION *collision, u32 num);
int ClothHitJoint(cVec *pos, cVec *parent, CLOTH_HIT_LIST *list); /* pushes pos out of the balls; 1: it touched one */

extern u8 D_00461600[]; /* the list and its shapes behind it */

static cVec Wind = cVec(0.0f, 0.0f, 0.0f); /* of the rooms: none */

INCLUDE_ASM(ClothInit__FP4cObjP10CLOTH_INFOP8PEN_INFOff);

INCLUDE_ASM(ClothMove__FP4cObjP10CLOTH_INFOP8PEN_INFO);

CLOTH_HIT_LIST *ClothMakeHitList(cObj *obj, CLOTH_COLLISION *collision, u32 num) {
    cVec posA;
    cVec posB;
    cVec pos;
    cVec axisX;
    cVec axisY;
    cVec axisZ;
    if (!collision) {
        return 0;
    }
    if (!num) {
        return 0;
    }
    if (!obj) {
        return 0;
    }
    CLOTH_HIT_LIST *list = (CLOTH_HIT_LIST *)D_00461600;
    list->m_Num = num;
    CLOTH_HIT *hit = (CLOTH_HIT *)(list + 1);
    list->m_pHit = hit;
    for (u32 i = 0; i < num; i++, collision++, hit++) {
        u8 noA = collision->m_PartsA;
        u8 noB = collision->m_PartsB;
        f32 rate = collision->m_Rate;
        cParts *pPartsA = obj->getParts(noA);
        cParts *pPartsB = obj->getParts(noB);
        posA = pPartsA->m_Mtx * collision->m_OfsA;
        posB = pPartsB->m_Mtx * collision->m_OfsB;
        if (posA.x == posB.x && posA.y == posB.y && posA.z == posB.z) {
            /* FAKE: the game compares the two places and does not use the result; what stood here is not known */
        }
        switch (collision->m_Type) {
        default:
        case CLOTH_COLLISION::BALL:
            hit->m_Type = CLOTH_COLLISION::BALL;
            pos.x = posB.x * rate + posA.x * (1.0f - rate);
            pos.y = posB.y * rate + posA.y * (1.0f - rate);
            pos.z = posB.z * rate + posA.z * (1.0f - rate);
            *(cVec *)hit->m_Pos = pos;
            hit->m_Radius = collision->m_Radius * obj->m_Scale.y;
            break;
        case CLOTH_COLLISION::CAPSULE:
            hit->m_Type = collision->m_Type;
            hit->m_Radius = collision->m_Radius;
            *(cVec *)hit->m_Pos = posA;
            *(cVec *)hit->m_PosEnd = posB;
            hit->m_Length = sqrtf((posA - posB).magnitudeSq());
            axisY = posB - posA;
            axisX.x = fpuAbs(axisY.x);
            axisX.z = fpuAbs(axisY.z);
            if (axisX.x < axisX.z) {
                axisZ.set(1.0f, 0.0f, 0.0f);
            } else {
                axisZ.set(0.0f, 0.0f, 1.0f);
            }
            sceVu0OuterProduct(axisX, axisY, axisZ);
            sceVu0OuterProduct(axisZ, axisX, axisY);
            axisX = axisX.normalize();
            axisY = axisY.normalize();
            axisZ = axisZ.normalize();
            hit->m_Mtx[0][0] = axisX.x;
            hit->m_Mtx[0][1] = axisX.y;
            hit->m_Mtx[0][2] = axisX.z;
            hit->m_Mtx[1][0] = axisY.x;
            hit->m_Mtx[1][1] = axisY.y;
            hit->m_Mtx[1][2] = axisY.z;
            hit->m_Mtx[2][0] = axisZ.x;
            hit->m_Mtx[2][1] = axisZ.y;
            hit->m_Mtx[2][2] = axisZ.z;
            hit->m_Mtx[3][0] = posA.x;
            hit->m_Mtx[3][1] = posA.y;
            hit->m_Mtx[3][2] = posA.z;
            MtxInverse(*(cMatrix *)hit->m_MtxInv, *(cMatrix *)hit->m_Mtx);
            break;
        }
    }
    return list;
}

int ClothHitJoint(cVec *pos, cVec *parent, CLOTH_HIT_LIST *list) {
    cMatrix mtx;
    cVec dir;
    cVec side;
    cVec axis;
    if (!list) {
        return 0;
    }
    f32 length = sqrtf((*pos - *parent).magnitudeSq());
    CLOTH_HIT *hit = list->m_pHit;
    int isHit = 0;
    for (u32 i = 0; i < list->m_Num; i++, hit++) {
        dir.x = pos->x - hit->m_Pos[0];
        dir.y = pos->y - hit->m_Pos[1];
        dir.z = pos->z - hit->m_Pos[2];
        f32 radiusSq = hit->m_Radius * hit->m_Radius;
        if (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z < radiusSq) {
            dir.x = hit->m_Pos[0] - parent->x;
            dir.y = hit->m_Pos[1] - parent->y;
            dir.z = hit->m_Pos[2] - parent->z;
            f32 distance = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            f32 num = radiusSq - length * length - distance * distance;
            f32 den = length * -2.0f * distance;
            f32 ang = capVu0Acos(num / den);
            if (ang > 0.01f && ang < 3.1315928f) {
                side.x = pos->x - parent->x;
                side.y = pos->y - parent->y;
                side.z = pos->z - parent->z;
                sceVu0OuterProduct(axis, dir, side);
                func_0015AF30(mtx, axis, V0001, ang);
                dir = dir.normalize();
                dir *= length;
                sceVu0ApplyMatrix(dir, mtx, dir);
                pos->x = parent->x + dir.x;
                pos->y = parent->y + dir.y;
                pos->z = parent->z + dir.z;
            } else {
                dir = dir.normalize();
                dir *= hit->m_Radius + 1.0f;
                pos->x = hit->m_Pos[0] + dir.x;
                pos->y = hit->m_Pos[1] + dir.y;
                pos->z = hit->m_Pos[2] + dir.z;
            }
            isHit = 1;
        }
    }
    return isHit;
}

INCLUDE_ASM(func_00106BF8);

INCLUDE_ASM(func_00107360);

INCLUDE_ASM(ClothReset__FP4cObjP10CLOTH_INFOP8PEN_INFO);
