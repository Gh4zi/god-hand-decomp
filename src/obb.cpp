#include "fpu.h"
#include "include_asm.h"
#include "libvu0.h"
#include "obb.h"
#include "range.h"

/* the square of the distance between two points */
inline f32 getDistSq(const cVec &a, const cVec &b) {
    return (a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y) + (a.z - b.z) * (a.z - b.z);
}

void TriangleGetNearestPos(cVec &nearest, const cVec &pos, const cVec &a, const cVec &b, const cVec &c) {
    cVec ab = b - a;
    cVec ac = c - a;
    cVec bc = c - b;
    cVec ofs;
    f32 abA = sceVu0InnerProduct(pos - a, ab);
    f32 abB = sceVu0InnerProduct(pos - b, a - b);
    f32 acA = sceVu0InnerProduct(pos - a, ac);
    f32 acC = sceVu0InnerProduct(pos - c, a - c);
    if (abA <= 0.0f && acA <= 0.0f) {
        nearest = a;
        return;
    }
    f32 bcB = sceVu0InnerProduct(pos - b, bc);
    f32 bcC = sceVu0InnerProduct(pos - c, b - c);
    if (abB <= 0.0f && bcB <= 0.0f) {
        nearest = b;
        return;
    }
    if (acC <= 0.0f && bcC <= 0.0f) {
        nearest = c;
        return;
    }
    cVec normal;
    sceVu0OuterProduct(normal, b - a, c - a);
    sceVu0OuterProduct(ofs, a - pos, b - pos);
    f32 areaC = sceVu0InnerProduct(normal, ofs);
    if (areaC <= 0.0f && abA >= 0.0f && abB >= 0.0f) {
        ofs = ab * (abA / (abA + abB));
        nearest = a + ofs;
        return;
    }
    sceVu0OuterProduct(ofs, b - pos, c - pos);
    f32 areaA = sceVu0InnerProduct(normal, ofs);
    if (areaA <= 0.0f && bcB >= 0.0f && bcC >= 0.0f) {
        ofs = bc * (bcB / (bcB + bcC));
        nearest = b + ofs;
        return;
    }
    sceVu0OuterProduct(ofs, c - pos, a - pos);
    f32 areaB = sceVu0InnerProduct(normal, ofs);
    if (areaB <= 0.0f && acA >= 0.0f && acC >= 0.0f) {
        ofs = ac * (acA / (acA + acC));
        nearest = a + ofs;
        return;
    }
    f32 rateA = areaA / (areaA + areaB + areaC);
    f32 rateB = areaB / (areaA + areaB + areaC);
    f32 rateC = 1.0f - rateA - rateB;
    nearest = a * rateA + b * rateB + c * rateC;
}

int SphereTriangle(const cVec &pos, f32 radius, const cVec &a, const cVec &b, const cVec &c, cVec *pNearest) {
    cVec nearest;
    cVec center = (a + b + c) / 3.0f;
    f32 distA = getDistSq(center, a);
    f32 distB = getDistSq(center, b);
    f32 distC = getDistSq(center, c);
    f32 size = maxF(distB, distA);
    size = maxF(size, distC);
    f32 radiusSq = radius * radius;
    if (size + radiusSq < getDistSq(pos, center)) {
        return 0;
    }
    TriangleGetNearestPos(nearest, pos, a, b, c);
    if (getDistSq(pos, nearest) <= radiusSq) {
        if (pNearest != NULL) {
            *pNearest = nearest;
        }
        return 1;
    }
    return 0;
}

int SphereSquare(const cVec &pos, f32 radius, const cVec &a, const cVec &b, const cVec &c, const cVec &d, cVec *pNearest) {
    cVec nearest1;
    cVec nearest2;
    cVec nearest;
    TriangleGetNearestPos(nearest1, pos, a, b, d);
    TriangleGetNearestPos(nearest2, pos, b, c, d);
    f32 dist = getDistSq(pos, nearest1);
    f32 dist2 = getDistSq(pos, nearest2);
    if (dist <= dist2) {
        nearest = nearest1;
    } else {
        nearest = nearest2;
        dist = dist2;
    }
    if (dist <= radius * radius) {
        if (pNearest != NULL) {
            *pNearest = nearest;
        }
        return 1;
    }
    return 0;
}

int LinePlane(const cVec &from, const cVec &to, const cVec &normal, const cVec &pos, cVec *pHit) {
    cVec dir = to - from;
    cVec axis;
    sceVu0Normalize(axis, normal);
    f32 height = sceVu0InnerProduct(axis, pos) - sceVu0InnerProduct(axis, from);
    f32 speed = sceVu0InnerProduct(axis, dir);
    if (speed == 0.0f) {
        return 0;
    }
    f32 rate = height / speed;
    if (rate >= 0.0f && rate <= 1.0f) {
        if (pHit != NULL) {
            *pHit = from + dir * rate;
        }
        return 1;
    }
    return 0;
}

int isInsideTriangle(const cVec *pPos, const cVec &pos) {
    cVec a = pPos[0] - pos;
    cVec b = pPos[1] - pos;
    cVec c = pPos[2] - pos;
    sceVu0Normalize(a, a);
    sceVu0Normalize(b, b);
    sceVu0Normalize(c, c);
    cVec bc;
    cVec ca;
    sceVu0OuterProduct(bc, b, c);
    sceVu0OuterProduct(ca, c, a);
    f32 dot = sceVu0InnerProduct(bc, ca);
    if (dot < 0.0f) {
        if (fpuAbs(dot) < 1e-06f) {
            return 1;
        }
        return 0;
    }
    cVec ab;
    sceVu0OuterProduct(ab, a, b);
    dot = sceVu0InnerProduct(bc, ab);
    if (dot < 0.0f) {
        if (fpuAbs(dot) < 1e-06f) {
            return 1;
        }
        return 0;
    }
    return 1;
}

int isInsideSquare(const cVec *pPos, const cVec &pos) {
    cVec edge[2];
    cVec normal;
    sceVu0Normalize(edge[0], pPos[1] - pPos[0]);
    sceVu0Normalize(edge[1], pPos[3] - pPos[0]);
    sceVu0OuterProduct(normal, edge[0], edge[1]);
    cVec a;
    cVec b;
    cVec c;
    cVec d;
    sceVu0Normalize(a, pPos[0] - pos);
    sceVu0Normalize(b, pPos[1] - pos);
    sceVu0Normalize(c, pPos[2] - pos);
    sceVu0Normalize(d, pPos[3] - pos);
    sceVu0OuterProduct(edge[0], a, b);
    f32 dot = sceVu0InnerProduct(normal, edge[0]);
    if (dot < 0.0f) {
        if (fpuAbs(dot) < 1e-06f) {
            return 1;
        }
        return 0;
    }
    sceVu0OuterProduct(edge[0], b, c);
    dot = sceVu0InnerProduct(normal, edge[0]);
    if (dot < 0.0f) {
        if (fpuAbs(dot) < 1e-06f) {
            return 1;
        }
        return 0;
    }
    sceVu0OuterProduct(edge[0], c, d);
    dot = sceVu0InnerProduct(normal, edge[0]);
    if (dot < 0.0f) {
        if (fpuAbs(dot) < 1e-06f) {
            return 1;
        }
        return 0;
    }
    sceVu0OuterProduct(edge[0], d, a);
    dot = sceVu0InnerProduct(normal, edge[0]);
    if (dot < 0.0f) {
        if (fpuAbs(dot) < 1e-06f) {
            return 1;
        }
        return 0;
    }
    return 1;
}

int LineTriangle(const cVec &from, const cVec &to, const cVec *pPos, cVec *pHit) {
    cVec normal;
    cVec hit;
    sceVu0OuterProduct(normal, pPos[1] - pPos[0], pPos[2] - pPos[0]);
    if (sceVu0InnerProduct(normal, to - from) >= 0.0f) {
        return 0;
    }
    if (!LinePlane(from, to, normal, pPos[0], &hit) || !isInsideTriangle(pPos, hit)) {
        return 0;
    }
    if (pHit != NULL) {
        *pHit = hit;
    }
    return 1;
}

int LineSquare(const cVec &from, const cVec &to, const cVec *pPos, const cVec &normal, cVec *pHit) {
    cVec hit;
    if (!LinePlane(from, to, normal, pPos[0], &hit) || !isInsideSquare(pPos, hit)) {
        return 0;
    }
    if (pHit != NULL) {
        *pHit = hit;
    }
    return 1;
}

void LineGetNearestPos(const cVec &from1, const cVec &to1, const cVec &from2, const cVec &to2, cVec &nearest1, cVec &nearest2) {
    cVec dir1 = to1 - from1;
    cVec dir2 = to2 - from2;
    cVec ofs = from1 - from2;
    f32 small = 0.01f;
    f32 sq1 = sceVu0InnerProduct(dir1, dir1);
    f32 sq2 = sceVu0InnerProduct(dir2, dir2);
    f32 ofs2 = sceVu0InnerProduct(dir2, ofs);
    f32 rate1;
    f32 rate2;
    if (sq1 <= small && sq2 <= 0.01f) {
        nearest1 = from1;
        nearest2 = from2;
        return;
    }
    if (sq1 <= small) {
        rate1 = 0.0f;
        rate2 = ofs2 / sq2;
        rate2 = limit(rate2, 0.0f, 1.0f);
    } else {
        f32 ofs1 = sceVu0InnerProduct(dir1, ofs);
        if (sq2 <= small) {
            rate2 = 0.0f;
            rate1 = limit(-ofs1 / sq1, 0.0f, 1.0f);
        } else {
            f32 dot = sceVu0InnerProduct(dir1, dir2);
            f32 area = sq1 * sq2 - dot * dot;
            if (area != 0.0f) {
                rate1 = limit((dot * ofs2 - ofs1 * sq2) / area, 0.0f, 1.0f);
            } else {
                rate1 = 0.0f;
            }
            rate2 = (dot * rate1 + ofs2) / sq2;
            if (rate2 < 0.0f) {
                rate2 = 0.0f;
                rate1 = limit(-ofs1 / sq1, 0.0f, 1.0f);
            } else if (rate2 > 1.0f) {
                rate2 = 1.0f;
                rate1 = limit((dot - ofs1) / sq1, 0.0f, 1.0f);
            }
        }
    }
    nearest1 = from1 + dir1 * rate1;
    nearest2 = from2 + dir2 * rate2;
}

INCLUDE_ASM(ObbCheckObb__FRC4cObbT0Pf);

void ObbGetNearestPos(const cVec &pos, const cObb &box, cVec &nearest) {
    cVec dir = pos - box.m_Center;
    nearest = box.m_Center;
    for (int i = 0; i < 3; i++) {
        cVec axis(box.m_Rot.m[i][0], box.m_Rot.m[i][1], box.m_Rot.m[i][2]);
        f32 dist = sceVu0InnerProduct(dir, axis);
        if (dist > box.m_Half.v[i]) {
            dist = box.m_Half.v[i];
        }
        if (dist < -box.m_Half.v[i]) {
            dist = -box.m_Half.v[i];
        }
        nearest += axis * dist;
    }
}

int LineSphere(const cVec &from, const cVec &to, const cVec &pos, f32 radius, cVec *pHit) {
    cVec ofs = from - pos;
    cVec dir = (to - from).normalize();
    f32 dot = sceVu0InnerProduct(ofs, dir);
    f32 height = sceVu0InnerProduct(ofs, ofs) - radius * radius;
    if (height > 0.0f && dot > 0.0f) {
        return 0;
    }
    f32 area = dot * dot - height;
    if (area < 0.0f) {
        return 0;
    }
    f32 length = -dot - fpuSqrt(area);
    if (getDistSq(to, from) < length * length) {
        return 0;
    }
    if (length < 0.0f) {
        length = 0.0f;
    }
    if (pHit != NULL) {
        *pHit = from + dir * length;
    }
    return 1;
}
