/* 99.61%, 761 of 761 instructions; five places in another order. Stuck: in front of the first loop the game loads 1.0f (of normalize, moved out of the loop) and then
   0.001f, ours 0.001f first. With 0.001f in the inner loop behind the first normalize the order is right, but then &temp (sp + 0xC0) gets $fp in place of its stack place (88%).
   Known: one i and one j for all loops; `dist` in the first five steps only (the number of instructions in front of gcse has to be 692 to 697: the order of the stack
   places; any three to eight copies do); the row of rot by pointer. Next: a natural reason for the three to eight instructions, small as part of a function. */
inline f32 absV(const f32 *x, int n) { return x[n] < 0.0f ? -x[n] : x[n]; }
#include "turn.h"
inline bool isApart(f32 a, f32 b, f32 dist) {
    return a + b < absF(dist);
}
bool ObbCheckObb(const cObb &a, const cObb &b, f32 *pDist) {
    f32 rot[4][4];
    f32 size[4][4];
    cVec axis[3];
    f32 small = 0.001f;
    f32 sizeA;
    f32 sizeB;
    f32 dist;
    u16 i;
    u16 j;
    *pDist = 0.0f;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            axis[0].set(a.m_Rot.m[i][0], a.m_Rot.m[i][1], a.m_Rot.m[i][2]);
            axis[1].set(b.m_Rot.m[j][0], b.m_Rot.m[j][1], b.m_Rot.m[j][2]);
            rot[i][j] = sceVu0InnerProduct(axis[0].normalize(), axis[1].normalize());
            size[i][j] = absV(rot[i], j) + small;
        }
    }
    cVec dir = b.m_Center - a.m_Center;
    axis[0].set(a.m_Rot.m[0][0], a.m_Rot.m[0][1], a.m_Rot.m[0][2]);
    axis[1].set(a.m_Rot.m[1][0], a.m_Rot.m[1][1], a.m_Rot.m[1][2]);
    axis[2].set(a.m_Rot.m[2][0], a.m_Rot.m[2][1], a.m_Rot.m[2][2]);
    dir = cVec(sceVu0InnerProduct(dir, axis[0].normalize()), sceVu0InnerProduct(dir, axis[1].normalize()), sceVu0InnerProduct(dir, axis[2].normalize()));
    for (i = 0; i < 3; i++) {
        sizeA = a.m_Half.v[i];
        sizeB = b.m_Half.x * size[i][0] + b.m_Half.y * size[i][1] + b.m_Half.z * size[i][2];
        if (absF(dir.v[i]) > sizeA + sizeB) {
            return false;
        }
        dist = sizeA + sizeB;
        if (*pDist < dist) {
            *pDist = dist;
        }
    }
    for (i = 0; i < 3; i++) {
        sizeA = a.m_Half.x * size[0][i] + a.m_Half.y * size[1][i] + a.m_Half.z * size[2][i];
        sizeB = b.m_Half.v[i];
        if (isApart(sizeA, sizeB, dir.x * rot[0][i] + dir.y * rot[1][i] + dir.z * rot[2][i])) {
            return false;
        }
        dist = sizeA + sizeB;
        if (*pDist < dist) {
            *pDist = dist;
        }
    }
    sizeA = a.m_Half.y * size[2][0] + a.m_Half.z * size[1][0];
    sizeB = b.m_Half.y * size[0][2] + b.m_Half.z * size[0][1];
    if (isApart(sizeA, sizeB, dir.z * rot[1][0] - dir.y * rot[2][0])) {
        return false;
    }
    dist = sizeA + sizeB;
    if (*pDist < dist) {
        *pDist = dist;
    }
    sizeA = a.m_Half.y * size[2][1] + a.m_Half.z * size[1][1];
    sizeB = b.m_Half.x * size[0][2] + b.m_Half.z * size[0][0];
    if (isApart(sizeA, sizeB, dir.z * rot[1][1] - dir.y * rot[2][1])) {
        return false;
    }
    dist = sizeA + sizeB;
    if (*pDist < dist) {
        *pDist = dist;
    }
    sizeA = a.m_Half.y * size[2][2] + a.m_Half.z * size[1][2];
    sizeB = b.m_Half.x * size[0][1] + b.m_Half.y * size[0][0];
    if (isApart(sizeA, sizeB, dir.z * rot[1][2] - dir.y * rot[2][2])) {
        return false;
    }
    dist = sizeA + sizeB;
    if (*pDist < dist) {
        *pDist = dist;
    }
    sizeA = a.m_Half.x * size[2][0] + a.m_Half.z * size[0][0];
    sizeB = b.m_Half.y * size[1][2] + b.m_Half.z * size[1][1];
    if (isApart(sizeA, sizeB, dir.x * rot[2][0] - dir.z * rot[0][0])) {
        return false;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    sizeA = a.m_Half.x * size[2][1] + a.m_Half.z * size[0][1];
    sizeB = b.m_Half.x * size[1][2] + b.m_Half.z * size[1][0];
    if (isApart(sizeA, sizeB, dir.x * rot[2][1] - dir.z * rot[0][1])) {
        return false;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    sizeA = a.m_Half.x * size[2][2] + a.m_Half.z * size[0][2];
    sizeB = b.m_Half.x * size[1][1] + b.m_Half.y * size[1][0];
    if (isApart(sizeA, sizeB, dir.x * rot[2][2] - dir.z * rot[0][2])) {
        return false;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    sizeA = a.m_Half.x * size[1][0] + a.m_Half.y * size[0][0];
    sizeB = b.m_Half.y * size[2][2] + b.m_Half.z * size[2][1];
    if (isApart(sizeA, sizeB, dir.y * rot[0][0] - dir.x * rot[1][0])) {
        return false;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    sizeA = a.m_Half.x * size[1][1] + a.m_Half.y * size[0][1];
    sizeB = b.m_Half.x * size[2][2] + b.m_Half.z * size[2][0];
    if (isApart(sizeA, sizeB, dir.y * rot[0][1] - dir.x * rot[1][1])) {
        return false;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    sizeA = a.m_Half.x * size[1][2] + a.m_Half.y * size[0][2];
    sizeB = b.m_Half.x * size[2][1] + b.m_Half.y * size[2][0];
    if (isApart(sizeA, sizeB, dir.y * rot[0][2] - dir.x * rot[1][2])) {
        return false;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    return true;
}
