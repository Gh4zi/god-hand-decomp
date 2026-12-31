/* MATCH, 118 of 118, with the inline product of two matrices below. It waits for the decision about this helper (process/leads/asm_vec.md). */
#include "cCollisionSolid.h"
#include "bit.h"
#include "libvu0.h"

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

void cCollisionSolidBox::update() {
    cMatrix world;
    world.setUnit();
    world.m[3][0] = m_Offset.x;
    world.m[3][1] = m_Offset.y;
    world.m[3][2] = m_Offset.z;
    vu0MulMatrix(world, *m_pMtx, world);
    for (int i = 0; i < CORNER_NUM; i++) {
        sceVu0ApplyMatrix(m_WorldCorner[i].v, world.m, m_Corner[i].v);
    }
    sceVu0ApplyMatrix(m_Obb.m_Center, *m_pMtx, m_Offset);
    cMatrix mtx(*m_pMtx);
    sceVu0CopyMatrix(m_Obb.m_Rot, mtx);
    m_Obb.m_Half = m_Size;
    m_Min.x = m_Obb.m_Center.x - m_Radius;
    m_Min.y = m_Obb.m_Center.y - m_Radius;
    m_Min.z = m_Obb.m_Center.z - m_Radius;
    m_Max.x = m_Obb.m_Center.x + m_Radius;
    m_Max.y = m_Obb.m_Center.y + m_Radius;
    m_Max.z = m_Obb.m_Center.z + m_Radius;
    bitOff(m_Flag, FLAG_HIT);
}

