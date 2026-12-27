#include "include_asm.h"
#include "cArea.h"
#include "cBoundingBox.h"
#include "capVu0.h"
#include "cCamera.h"
#include "classCFILTER_TAG.h"
#include "fpu.h"
#include "motion_math.h"
#include "mtx.h"
#include "obb.h"

INCLUDE_ASM(Adjust_theta__Ff);

INCLUDE_ASM(Adjust_theta_vec__FPf);

INCLUDE_ASM(capVu0Length__FPCf);

INCLUDE_ASM(capVu0LengthSq__FPCf);

INCLUDE_ASM(capVu0LengthAB__FPCfT0);

INCLUDE_ASM(capVu0MagnitudeXZ__FPCfT0);

INCLUDE_ASM(capVu0MagnitudeSqXZ__FPCfT0);

INCLUDE_ASM(capVu0AddVectorXYZ__FPfPCfT1);

INCLUDE_ASM(capVu0Sin__Ff);

INCLUDE_ASM(capVu0Cos__Ff);

INCLUDE_ASM(capVu0SinCos__FPff);

f32 capVu0Acos(f32 x) {
    f32 y = fpuSqrt(1.0f - x * x);
    return capVu0Atan2(y, x);
}

INCLUDE_ASM(capVu0Atan2__Fff);

INCLUDE_ASM(capVu0ApplyMatrixXYZ__FPfPA3_CfPCf);

bool cArea::HitCheck(const cVec &pos) const {
    switch (m_Kind) {
    case KIND_QUAD:
        return hitCheckQuad(pos);
    case KIND_CIRCLE:
        return hitCheckCircle(pos);
    }
    return false;
}

bool cArea::HitCheck(const cVec &pos, f32 scale) const {
    switch (m_Kind) {
    case KIND_QUAD:
        return hitCheckQuad(pos, scale);
    case KIND_CIRCLE:
        return hitCheckCircle(pos, scale);
    }
    return false;
}

bool cArea::hitCheckQuad(const cVec &pos) const {
    cVec a;
    cVec b;
    cVec c;
    cVec d;
    f32 y = pos.y;
    f32 low = m_Y;
    f32 high = low + m_Height;
    if (y < low) {
        return false;
    }
    if (high < y) {
        return false;
    }
    a.set(m_Corner[0].x, 0.0f, m_Corner[0].z);
    b.set(m_Corner[1].x, 0.0f, m_Corner[1].z);
    c.set(m_Corner[2].x, 0.0f, m_Corner[2].z);
    d.set(m_Corner[3].x, 0.0f, m_Corner[3].z);
    return isInsideQuad(pos, a, b, c, d) != 0;
}

bool cArea::hitCheckCircle(const cVec &pos) const {
    f32 y = pos.y;
    f32 low = m_Y;
    f32 high = low + m_Height;
    if (y < low) {
        return false;
    }
    if (high < y) {
        return false;
    }
    f32 dx = pos.x - m_Corner[0].x;
    f32 dz = pos.z - m_Corner[0].z;
    if (fpuSqrt(dx * dx + dz * dz) < m_Radius) {
        return true;
    }
    return false;
}

bool cArea::hitCheckQuad(const cVec &pos, f32 scale) const {
    cVec a;
    cVec b;
    cVec c;
    cVec d;
    cVec center;
    f32 low = m_Y;
    f32 high = m_Height;
    f32 middle = high * 0.5f + low;
    high += low;
    low = (low - middle) * scale + middle;
    high = (high - middle) * scale + middle;
    if (pos.y < low) {
        return false;
    }
    if (high < pos.y) {
        return false;
    }
    f32 x0 = m_Corner[0].x;
    f32 z0 = m_Corner[0].z;
    f32 x1 = m_Corner[1].x;
    f32 z1 = m_Corner[1].z;
    f32 x2 = m_Corner[2].x;
    f32 z2 = m_Corner[2].z;
    f32 x3 = m_Corner[3].x;
    f32 z3 = m_Corner[3].z;
    a.set(x0, 0.0f, z0);
    b.set(x1, 0.0f, z1);
    c.set(x2, 0.0f, z2);
    d.set(x3, 0.0f, z3);
    center = (a + b + c + d) / 4.0f;
    a.set((x0 - center.x) * scale + center.x, 0.0f, (z0 - center.z) * scale + center.z);
    b.set((x1 - center.x) * scale + center.x, 0.0f, (z1 - center.z) * scale + center.z);
    c.set((x2 - center.x) * scale + center.x, 0.0f, (z2 - center.z) * scale + center.z);
    d.set((x3 - center.x) * scale + center.x, 0.0f, (z3 - center.z) * scale + center.z);
    return isInsideQuad(pos, a, b, c, d) != 0;
}

bool cArea::hitCheckCircle(const cVec &pos, f32 scale) const {
    f32 y = pos.y * scale;
    f32 low = m_Y;
    f32 high = low + m_Height;
    if (y < low) {
        return false;
    }
    if (high < y) {
        return false;
    }
    f32 dx = pos.x - m_Corner[0].x * scale;
    f32 dz = pos.z - m_Corner[0].z * scale;
    if (fpuSqrt(dx * dx + dz * dz) < m_Radius) {
        return true;
    }
    return false;
}

void cArea::set(const cVec &pos, u8 kind, f32 width, f32 depth, f32 height) {
    field_0x00 = 1;
    m_Kind = kind;
    field_0x02 = 0;
    switch (kind) {
    case KIND_QUAD: {
        f32 x = width * 0.5f;
        f32 z = depth * 0.5f;
        m_Y = pos.y;
        m_Height = height;
        m_Radius = x;
        m_Corner[0].x = pos.x - x;
        m_Corner[0].z = pos.z - z;
        m_Corner[1].x = pos.x - x;
        m_Corner[1].z = pos.z + z;
        m_Corner[2].x = pos.x + x;
        m_Corner[2].z = pos.z + z;
        m_Corner[3].x = pos.x + x;
        m_Corner[3].z = pos.z - z;
        break;
    }
    case KIND_CIRCLE:
        m_Corner[0].x = pos.x;
        m_Corner[0].z = pos.z;
        m_Y = pos.y;
        m_Height = height;
        m_Radius = width * 0.5f;
        m_Corner[1].x = 0.0f;
        m_Corner[1].z = 0.0f;
        m_Corner[2].x = 0.0f;
        m_Corner[2].z = 0.0f;
        m_Corner[3].x = 0.0f;
        m_Corner[3].z = 0.0f;
        break;
    }
}

void cArea::AreaGetCenterPos(cVec &pos) {
    switch (m_Kind) {
    case KIND_QUAD:
        pos.x = (m_Corner[0].x + m_Corner[1].x + m_Corner[2].x + m_Corner[3].x) * 0.25f;
        pos.y = m_Y;
        pos.z = (m_Corner[0].z + m_Corner[1].z + m_Corner[2].z + m_Corner[3].z) * 0.25f;
        break;
    case KIND_CIRCLE:
        pos.x = m_Corner[0].x;
        pos.y = m_Y;
        pos.z = m_Corner[0].z;
        break;
    }
}

cBoundingBox::cBoundingBox() {
    m_Center[0] = 0.0f;
    m_Center[1] = 0.0f;
    m_Center[2] = 0.0f;
    m_Half[0] = 0.0f;
    m_Half[1] = 0.0f;
    m_Half[2] = 0.0f;
}

cBoundingBox::~cBoundingBox() {
}

void cBoundingBox::set(f32 minX, f32 maxX, f32 minY, f32 maxY, f32 minZ, f32 maxZ) {
    f32 x = (maxX - minX) * 0.5f;
    f32 y = (maxY - minY) * 0.5f;
    f32 z = (maxZ - minZ) * 0.5f;
    m_Center[0] = x + minX;
    m_Center[1] = y + minY;
    m_Center[2] = z + minZ;
    m_Half[0] = x;
    m_Half[1] = y;
    m_Half[2] = z;
}

/* the six bits of ApplyMatrixClip for each of the last four corners */
#define CLIP_ALL(bit) ((bit) | (bit) << 6 | (bit) << 12 | (bit) << 18)

/* the first three rows. GUESS: the name */
static inline void copyRot(cMatrix &dst, const cMatrix &src) {
    sceVu0CopyVector(dst.m[0], src.m[0]);
    sceVu0CopyVector(dst.m[1], src.m[1]);
    sceVu0CopyVector(dst.m[2], src.m[2]);
}

int cBoundingBox::isInView(const cMatrix &mtx) const {
    cVec center(m_Center[0], m_Center[1], m_Center[2]);
    center = mtx * center;
    cMatrix m;
    copyRot(m, mtx);
    m.m[3][0] = center.x;
    m.m[3][1] = center.y;
    m.m[3][2] = center.z;
    m.m[3][3] = 1.0f;
    cVec corner[8] = {
        cVec(-m_Half[0], m_Half[1], -m_Half[2]),
        cVec(m_Half[0], m_Half[1], -m_Half[2]),
        cVec(-m_Half[0], m_Half[1], m_Half[2]),
        cVec(m_Half[0], m_Half[1], m_Half[2]),
        cVec(-m_Half[0], -m_Half[1], -m_Half[2]),
        cVec(m_Half[0], -m_Half[1], -m_Half[2]),
        cVec(-m_Half[0], -m_Half[1], m_Half[2]),
        cVec(m_Half[0], -m_Half[1], m_Half[2])
    };
    MtxMultiply(m, CamWork()->m_ClipMtx2, m);
    sceVu0FVECTOR v;
    ApplyMatrixClip(v, m.m, corner[0].v);
    ApplyMatrixClipNext(v, corner[1].v);
    ApplyMatrixClipNext(v, corner[3].v);
    u32 top = ApplyMatrixClipNext(v, corner[2].v);
    ApplyMatrixClipNext(v, corner[4].v);
    ApplyMatrixClipNext(v, corner[5].v);
    ApplyMatrixClipNext(v, corner[7].v);
    u32 bottom = ApplyMatrixClipNext(v, corner[6].v);
    if (((top & CLIP_ALL(0x08)) == CLIP_ALL(0x08) && (bottom & CLIP_ALL(0x08)) == CLIP_ALL(0x08)) ||
        ((top & CLIP_ALL(0x04)) == CLIP_ALL(0x04) && (bottom & CLIP_ALL(0x04)) == CLIP_ALL(0x04)) ||
        ((top & CLIP_ALL(0x02)) == CLIP_ALL(0x02) && (bottom & CLIP_ALL(0x02)) == CLIP_ALL(0x02)) ||
        ((top & CLIP_ALL(0x01)) == CLIP_ALL(0x01) && (bottom & CLIP_ALL(0x01)) == CLIP_ALL(0x01)) ||
        ((top & CLIP_ALL(0x20)) == CLIP_ALL(0x20) && (bottom & CLIP_ALL(0x20)) == CLIP_ALL(0x20)) ||
        ((top & CLIP_ALL(0x10)) == CLIP_ALL(0x10) && (bottom & CLIP_ALL(0x10)) == CLIP_ALL(0x10))) {
        return 0;
    }
    return 1;
}

int cBoundingBox::isNear(const cMatrix &mtx, f32 dist) const {
    cVec center(m_Center[0], m_Center[1], m_Center[2]);
    center = mtx * center;
    cMatrix m;
    MtxCopy(m, mtx);
    m.m[3][0] = m.m[3][1] = m.m[3][2] = 0.0f;
    cVec corner[8] = {
        cVec(-m_Half[0], m_Half[1], -m_Half[2]),
        cVec(m_Half[0], m_Half[1], -m_Half[2]),
        cVec(-m_Half[0], m_Half[1], m_Half[2]),
        cVec(m_Half[0], m_Half[1], m_Half[2]),
        cVec(-m_Half[0], -m_Half[1], -m_Half[2]),
        cVec(m_Half[0], -m_Half[1], -m_Half[2]),
        cVec(-m_Half[0], -m_Half[1], m_Half[2]),
        cVec(m_Half[0], -m_Half[1], m_Half[2])
    };
    for (int i = 0; i < 8; i++) {
        corner[i] *= m;
        corner[i] += center;
        corner[i] *= CamWork()->m_ScreenMtx;
    }
    f32 depth = corner[0].w;
    if (corner[1].w < depth) {
        depth = corner[1].w;
    }
    if (corner[2].w < depth) {
        depth = corner[2].w;
    }
    if (corner[3].w < depth) {
        depth = corner[3].w;
    }
    if (corner[4].w < depth) {
        depth = corner[4].w;
    }
    if (corner[5].w < depth) {
        depth = corner[5].w;
    }
    if (corner[6].w < depth) {
        depth = corner[6].w;
    }
    if (corner[7].w < depth) {
        depth = corner[7].w;
    }
    if (dist < depth) {
        return 0;
    }
    return 1;
}

int isNearBox(const cBoundingBox &box, const cMatrix &mtx, const cVec &pos, f32 x, f32 y, f32 z) {
    cVec center(box.m_Center[0], box.m_Center[1], box.m_Center[2]);
    center = mtx * center;
    f32 sizeX = box.m_Half[0] + x;
    f32 sizeY = box.m_Half[1] + y;
    f32 sizeZ = box.m_Half[2] + z;
    if (pos.y <= center.y + sizeY && pos.y >= center.y - sizeY && pos.x <= center.x + sizeX && pos.x >= center.x - sizeX &&
        pos.z <= center.z + sizeZ && pos.z >= center.z - sizeZ) {
        return 1;
    }
    return 0;
}

cBoundingBox &cBoundingBox::add(const cBoundingBox &box) {
    f32 minX, maxX, minY, maxY, minZ, maxZ;
    f32 a = m_Center[0] - m_Half[0];
    minX = box.m_Center[0] - box.m_Half[0];
    if (a < minX) {
        minX = a;
    }
    a = m_Center[0] + m_Half[0];
    maxX = box.m_Center[0] + box.m_Half[0];
    if (a > maxX) {
        maxX = a;
    }
    a = m_Center[1] - m_Half[1];
    minY = box.m_Center[1] - box.m_Half[1];
    if (a < minY) {
        minY = a;
    }
    a = m_Center[1] + m_Half[1];
    maxY = box.m_Center[1] + box.m_Half[1];
    if (a > maxY) {
        maxY = a;
    }
    a = m_Center[2] - m_Half[2];
    minZ = box.m_Center[2] - box.m_Half[2];
    if (a < minZ) {
        minZ = a;
    }
    a = m_Center[2] + m_Half[2];
    maxZ = box.m_Center[2] + box.m_Half[2];
    if (a > maxZ) {
        maxZ = a;
    }
    set(minX, maxX, minY, maxY, minZ, maxZ);
    return *this;
}

int cBoundingBox::isHitLine(const cMatrix &mtx, const cVec *pLine, int num) const {
    /* the corners of each side */
    static const int side[6][4] = {{4, 5, 1, 0}, {2, 3, 7, 6}, {0, 2, 6, 4}, {5, 7, 3, 1}, {0, 1, 3, 2}, {6, 7, 5, 4}};
    cVec center(m_Center[0], m_Center[1], m_Center[2]);
    center = mtx * center;
    cMatrix m;
    copyRot(m, mtx);
    sceVu0CopyVector(m.m[3], center.v);
    cVec corner[8] = {
        cVec(-m_Half[0], m_Half[1], -m_Half[2]),
        cVec(m_Half[0], m_Half[1], -m_Half[2]),
        cVec(-m_Half[0], m_Half[1], m_Half[2]),
        cVec(m_Half[0], m_Half[1], m_Half[2]),
        cVec(-m_Half[0], -m_Half[1], -m_Half[2]),
        cVec(m_Half[0], -m_Half[1], -m_Half[2]),
        cVec(-m_Half[0], -m_Half[1], m_Half[2]),
        cVec(m_Half[0], -m_Half[1], m_Half[2])
    };
    for (u32 i = 0; i < 8; i++) {
        corner[i] = m * corner[i];
    }
    cVec quad[4];
    cVec hit;
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 4; j++) {
            quad[j] = corner[side[i][j]];
        }
        /* out of the box */
        cVec normal = (quad[0] - quad[1]).normalize().cross((quad[2] - quad[1]).normalize()).normalize();
        for (int j = 0; j < num; j++) {
            if (LineSquare(pLine[j * 2], pLine[j * 2 + 1], quad, normal, &hit)) {
                if ((pLine[j * 2 + 1] - pLine[j * 2]).dot(normal) < 0.0f) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
