/* MATCH, 389 of 389, with the inline product of two matrices below. It waits for the decision about this helper (process/leads/asm_vec.md).
   What decided: `.m` in the calls that take the matrix directly (view, proj), the conversion of cMatrix elsewhere. MTX_PACKET::m_ClipMtx gets cCamera::m_ScreenMtx: rename it.
   makeTagRate (0x14c7e8) is the same text with another camera; it was not written yet. */
#include "display.h"
#include "math.h"

extern cMatrix CamClipMtx; /* cCamera::m_ClipMtx */
extern cMatrix ScreenMtx;

/* d = a * b */
inline void vu0MulMatrix(f32 (*d)[4], const f32 (*a)[4], const f32 (*b)[4]) {
    __asm__ __volatile__(
        "lqc2 $vf4, 0(%1)\n"
        "lqc2 $vf5, 16(%1)\n"
        "lqc2 $vf6, 32(%1)\n"
        "lqc2 $vf7, 48(%1)\n"
        "lqc2 $vf8, 0(%2)\n"
        "lqc2 $vf9, 16(%2)\n"
        "lqc2 $vf10, 32(%2)\n"
        "lqc2 $vf11, 48(%2)\n"
        "vmulax.xyzw ACC, $vf4, $vf8x\n"
        "vmadday.xyzw ACC, $vf5, $vf8y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf8z\n"
        "vmaddw.xyzw $vf12, $vf7, $vf8w\n"
        "vmulax.xyzw ACC, $vf4, $vf9x\n"
        "vmadday.xyzw ACC, $vf5, $vf9y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf9z\n"
        "vmaddw.xyzw $vf13, $vf7, $vf9w\n"
        "vmulax.xyzw ACC, $vf4, $vf10x\n"
        "vmadday.xyzw ACC, $vf5, $vf10y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf10z\n"
        "vmaddw.xyzw $vf14, $vf7, $vf10w\n"
        "vmulax.xyzw ACC, $vf4, $vf11x\n"
        "vmadday.xyzw ACC, $vf5, $vf11y\n"
        "vmaddaz.xyzw ACC, $vf6, $vf11z\n"
        "vmaddw.xyzw $vf15, $vf7, $vf11w\n"
        "sqc2 $vf12, 0(%0)\n"
        "sqc2 $vf13, 16(%0)\n"
        "sqc2 $vf14, 32(%0)\n"
        "sqc2 $vf15, 48(%0)"
        :
        : "r"(d), "r"(a), "r"(b)
        : "memory");
}

/* The distance of the picture from the eye, in pixels. GUESS: the name; the same as in cCamera.cpp */
inline f32 calcScreenDist(f32 fov) { return DISPLAY_HF / DISPLAY_SCALE_Y * 0.5f / tanf(fov * PI / 360.0f); }

void cModel::makeTag() {
    MTX_PACKET *packet = m_pMtxPacket[Sys.m_FrameNo & 1];
    if (!(getMeshPtr(0)->m_pInfo->m_Flag & 0x200000)) {
        vu0MulMatrix(packet->m_ClipMtx, CamWork()->m_ScreenMtx, m_Mtx);
        vu0MulMatrix(packet->m_CamClipMtx, CamClipMtx, m_Mtx);
        sceVu0CopyMatrix(packet->m_ScreenMtx, ScreenMtx);
    } else {
        sceVu0CopyMatrix(packet->m_ClipMtx, CamWork()->m_ScreenMtx);
        sceVu0CopyMatrix(packet->m_CamClipMtx, CamClipMtx);
        sceVu0CopyMatrix(packet->m_ScreenMtx, ScreenMtx);
    }
    sceVu0UnitMatrix(packet->m_TexMtx);
    if (m_ModelFlag & 0x80000) {
        cMatrix view;
        sceVu0FVECTOR eye;
        sceVu0FVECTOR dir;
        sceVu0FVECTOR up;
        eye[0] = 0.0f;
        eye[1] = 0.0f;
        eye[2] = 50.0f;
        eye[3] = 1.0f;
        dir[0] = 0.0f;
        dir[1] = 0.0f;
        dir[2] = -1.0f;
        dir[3] = 1.0f;
        up[0] = 0.0f;
        up[1] = 1.0f;
        up[2] = 0.0f;
        up[3] = 1.0f;
        sceVu0CameraMatrix(view.m, eye, dir, up);
        cMatrix proj;
        sceVu0ViewScreenMatrix(proj.m, calcScreenDist(CamWork()->m_Fov), (f32)DISPLAY_W / 640.0f, DISPLAY_SCALE_Y, m_RotAdd.x + 2048.0f, m_RotAdd.y + 2048.0f, 1.0f, 65535.0f, 0.1f, 600.0f);
        proj.m[0][0] = -proj.m[0][0];
        proj.m[1][1] = -proj.m[1][1];
        cMatrix mtx;
        MtxMultiply(mtx, proj, view);
        sceVu0CopyMatrix(packet->m_ClipMtx, mtx);
        vu0MulMatrix(packet->m_ClipMtx, packet->m_ClipMtx, m_Mtx);
        cMatrix clip;
        cMatrix screen;
        cMatrix cam;
        MtxCopy(cam, view);
        f32 dist = tanf(CamWork()->m_Fov * PI / 360.0f);
        f32 scaleY = DISPLAY_SCALE_Y;
        f32 scaleX = (f32)DISPLAY_W / 640.0f;
        dist = DISPLAY_HF / scaleY * 0.5f / dist;
        f32 w = 160.0f / dist;
        sceVu0UnitMatrix(clip);
        clip.m[2][2] = (600.0f + 0.1f) / (600.0f - 0.1f);
        clip.m[3][2] = -2.0f * 600.0f * 0.1f / (600.0f - 0.1f);
        clip.m[2][3] = 1.0f;
        clip.m[3][3] = 0.0f;
        clip.m[0][0] = -(2.0f * 0.1f / (w + w));
        clip.m[1][1] = -(2.0f * 0.1f / (w + w));
        MtxMul(clip, cam);
        sceVu0InversMatrix(screen, clip);
        sceVu0UnitMatrix(screen);
        screen.m[0][0] = dist * scaleX * w / 0.1f;
        screen.m[1][1] = dist * scaleY * w / 0.1f;
        screen.m[2][2] = -32767.0f;
        screen.m[3][2] = 32768.0f;
        screen.m[3][0] = 2048.0f;
        screen.m[3][1] = 2048.0f;
        screen.m[3][3] = 1.0f;
        vu0MulMatrix(packet->m_CamClipMtx, clip, m_Mtx);
        sceVu0CopyMatrix(packet->m_ScreenMtx, screen);
    }
}
