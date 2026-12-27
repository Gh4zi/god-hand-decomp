#include "display.h"
#include "fpu.h"
#include "gp.h"
#include "include_asm.h"
#include "libvu0.h"
#include "math.h"
#include "mtx.h"
#include "Quaternion.h"
#include "range.h"
#include "Sys.h"
#include "vec.h"

void Quaternion::GetEulerXYZ(cVec &rot) const {
    f32 x2 = x + x;
    f32 y2 = y + y;
    f32 z2 = z + z;
    f32 s = -(x * z2 - w * y2);
    if (s >= 1.0f) {
        s = 1.0f;
    } else if (s <= -1.0f) {
        s = -1.0f;
    }
    f32 ang = asinf(s);
    rot.y = ang;
    f32 xx = x * x2;
    f32 xy = x * y2;
    f32 zz = z * z2;
    f32 wz = w * z2;
    if (ang < PI / 2.0f) {
        if (ang > -PI / 2.0f) {
            f32 yy = y * y2;
            rot.x = capVu0Atan2(y * z2 + w * x2, 1.0f - (xx + yy));
            rot.z = capVu0Atan2(xy + wz, 1.0f - (yy + zz));
        } else {
            rot.x = -capVu0Atan2(xy - wz, 1.0f - (xx + zz));
            rot.z = 0.0f;
        }
    } else {
        rot.x = capVu0Atan2(xy - wz, 1.0f - (xx + zz));
        rot.z = 0.0f;
    }
}

void Quaternion::SetEulerXYZ(const cVec &rot) {
    f32 angX = rot.x * 0.5f;
    f32 angY = rot.y * 0.5f;
    f32 angZ = rot.z * 0.5f;
    f32 sinX = sinf(angX);
    f32 cosX = cosf(angX);
    f32 sinY = sinf(angY);
    f32 cosY = cosf(angY);
    f32 sinZ = sinf(angZ);
    f32 cosZ = cosf(angZ);
    x = sinX * cosY * cosZ - cosX * sinY * sinZ;
    y = cosX * cosZ * sinY + sinX * sinZ * cosY;
    z = cosX * cosY * sinZ - sinX * sinY * cosZ;
    w = cosX * cosZ * cosY + sinX * sinZ * sinY;
}

void Quaternion::Interpolate(const Quaternion &a, const Quaternion &b, f32 rate) {
    f32 sign = 1.0f;
    f32 dot = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
    if (dot < 0.0f) {
        sign = -1.0f;
    }
    dot *= sign;
    f32 rateA;
    f32 rateB;
    if (dot < 0.99999f) {
        f32 s = sqrtf(1.0f - dot * dot);
        f32 ang = capVu0Atan2(s, dot);
        f32 inv = 1.0f / s;
        rateB = sinf(rate * ang) * inv;
        rateA = sinf((1.0f - rate) * ang) * inv;
    } else {
        rateB = rate;
        rateA = 1.0f - rateB;
    }
    rateB *= sign;
    x = a.x * rateA + b.x * rateB;
    y = a.y * rateA + b.y * rateB;
    z = a.z * rateA + b.z * rateB;
    w = a.w * rateA + b.w * rateB;
}

void Quaternion::SetVectorRotation(const cVec &from, const cVec &to) {
    cVec axis = from.cross(to);
    f32 dot = from.dot(to);
    dot = limit2(dot, -1.0f, 1.0f);
    f32 s = sqrtf((dot + 1.0f) * 2.0f);
    f32 inv = 1.0f / s;
    x = axis.x * inv;
    y = axis.y * inv;
    z = axis.z * inv;
    w = s * 0.5f;
}

void Quaternion::SetCoordinateRotationZ(const cVec &dir, const cVec &up) {
    cVec z(dir);
    cVec x = up.cross(z).normalize();
    cVec y = z.cross(x).normalize();
    cMatrix mtx;
    sceVu0UnitMatrix(mtx.m);
    mtx.m[0][0] = x.x;
    mtx.m[0][1] = x.y;
    mtx.m[0][2] = x.z;
    mtx.m[1][0] = y.x;
    mtx.m[1][1] = y.y;
    mtx.m[1][2] = y.z;
    mtx.m[2][0] = z.x;
    mtx.m[2][1] = z.y;
    mtx.m[2][2] = z.z;
    SetRotationMatrix(mtx);
}

void Quaternion::SetCoordinateRotationXZ(const cVec &side, const cVec &dir) {
    cVec z(dir);
    cVec y = z.cross(side).normalize();
    cVec x = y.cross(z).normalize();
    cMatrix mtx;
    sceVu0UnitMatrix(mtx.m);
    mtx.m[0][0] = x.x;
    mtx.m[0][1] = x.y;
    mtx.m[0][2] = x.z;
    mtx.m[1][0] = y.x;
    mtx.m[1][1] = y.y;
    mtx.m[1][2] = y.z;
    mtx.m[2][0] = z.x;
    mtx.m[2][1] = z.y;
    mtx.m[2][2] = z.z;
    SetRotationMatrix(mtx);
}

cVec Quaternion::Rotate(const cVec &v) const {
    Quaternion r = *this * Quaternion(v.x, v.y, v.z, 0.0f) * Conjugate();
    return cVec(r.x, r.y, r.z);
}

void MtxInitRotAxis(cMatrix &mtx, const cVec &axis, const cVec &pos, f32 ang) {
    cMatrix rot;
    cMatrix back;
    if (axis.x == 0.0f && axis.z == 0.0f) {
        f32 angZ = -capVu0Atan2(axis.y, 0.0f);
        sceVu0RotMatrixZ(rot, UnitMtx, angZ);
    } else {
        f32 angY = capVu0Atan2(axis.z, axis.x);
        sceVu0RotMatrixY(rot, UnitMtx, angY);
        sceVu0RotMatrixZ(rot, rot, -capVu0Atan2(axis.y, fpuSqrt(axis.x * axis.x + axis.z * axis.z)));
    }
    sceVu0TransposeMatrix(back, rot);
    sceVu0RotMatrixX(rot, rot, ang);
    sceVu0MulMatrix(mtx, back, rot);
    f32 ofs[4];
    MtxApply(ofs, mtx, pos);
    sceVu0SubVector(mtx[3], pos, ofs);
    mtx[3][3] = 1.0f;
}

void *Gp_allocPacket(u32 size) {
    return Gp_alloc(size);
}

void Gp_init() {
    Gp_reset();
}

void Gp_reset() {
    g_pGpWork = g_GpWork[Sys.m_FrameNo & 1];
}

void *Gp_alloc(u32 size) {
    u8 *p = g_pGpWork;
    u8 *next = p + size;
    if (next > g_GpWork[Sys.m_FrameNo & 1] + GP_WORK_SIZE) {
        return NULL;
    }
    g_pGpWork = next;
    return p;
}

INCLUDE_ASM(Gp_draw_line__FPA3_CfUiUi7eOtTypeUiPC7GP_INFO);

INCLUDE_ASM(Gp_draw_poly3__FPA3_CfUiUi7eOtTypeUi);

INCLUDE_ASM(Gp_draw_poly4__FPA3_CfUiUiPC7GP_INFO7eOtTypeUi);

INCLUDE_ASM(Gp_draw_polyFT4__FPA3_CfUiUiPUiUiUiPC7GP_INFO7eOtTypeUi);

INCLUDE_ASM(Gp_draw_fan__FPA3_CfPCfT1UiUiiPUiUiUiPC7GP_INFO7eOtTypeUi);

void Gp_draw_rect(f32 x, f32 y, f32 z, f32 w, f32 h, u32 color, f32 angle, const GP_INFO *info, eOtType otType, u32 otNo, u32 corner) {
    cVec pos[4];
    cVec rot(0.0f, 0.0f, angle);
    cMatrix m;
    MtxInitRotVec(m, rot, 0);
    pos[0].set(-w, -h, z);
    pos[1].set(w, -h, z);
    pos[2].set(-w, h, z);
    pos[3].set(w, h, z);
    if (corner & 1) {
        pos[0].x = 0.0f;
        pos[2].x = 0.0f;
    }
    pos[0] = m * pos[0];
    pos[1] = m * pos[1];
    pos[2] = m * pos[2];
    pos[3] = m * pos[3];
    cVec scale(DISPLAY_W / 640.0f / (448.0f / 480.0f), DISPLAY_SCALE_Y, 1.0f);
    pos[0] *= scale;
    pos[1] *= scale;
    pos[2] *= scale;
    pos[3] *= scale;
    cVec ofs(x, y, 0.0f);
    pos[0] = pos[0] + ofs;
    pos[1] = pos[1] + ofs;
    pos[2] = pos[2] + ofs;
    pos[3] = pos[3] + ofs;
    Gp_draw_poly4((const f32 (*)[4])pos, color, 1, info, otType, otNo);
}

INCLUDE_ASM(Gp_draw_polyG4__FPA3_CfPCUiUi7eOtTypeUi);

INCLUDE_ASM(Gp_draw_spriteFT4__FPA3_CfUiUiPUiUiUiPC7GP_INFO7eOtTypeUi);

INCLUDE_ASM(Gp_draw_spriteTim2__FPA3_CfUiUiPUiUiUiPC7GP_INFO7eOtTypeUi);

INCLUDE_ASM(Gp_draw_sprite__FPA3_CfUiUiPC7GP_INFO7eOtTypeUi);

INCLUDE_ASM(func_0015DDF8);

INCLUDE_ASM(func_0015E0A0);

INCLUDE_ASM(func_0015E2E0);

INCLUDE_ASM(func_0015E510);

INCLUDE_ASM(func_0015E708);

INCLUDE_ASM(func_0015E8B8);
