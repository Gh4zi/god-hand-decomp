#include "texture.h"
#include "include_asm.h"
#include "mtx.h"
#include "vec.h"

void VecCopy(cVec &d, const cVec &s) {
    sceVu0CopyVector(d.v, s.v);
}

void VecSet(cVec &d, f32 x, f32 y, f32 z) {
    d.x = x;
    d.y = y;
    d.z = z;
    d.w = 1.0f;
}

void VecAdd(cVec &d, const cVec &a, const cVec &b) {
    d.x = a.x + b.x;
    d.y = a.y + b.y;
    d.z = a.z + b.z;
    d.w = 1.0f;
}

void VecSub(cVec &d, const cVec &a, const cVec &b) {
    d.x = a.x - b.x;
    d.y = a.y - b.y;
    d.z = a.z - b.z;
    d.w = 1.0f;
}

void VecMul(cVec &d, const cVec &a, const cVec &b) {
    d.x = a.x * b.x;
    d.y = a.y * b.y;
    d.z = a.z * b.z;
    d.w = 1.0f;
}

void VecRotVec(cVec &d, const cVec &s, const cVec &rot, u8 order) {
    cMatrix mtx;
    MtxInitRotVec(mtx, rot, order);
    MtxMulVec(d, mtx, s);
}

void VecRotY(cVec &d, const cVec &s, f32 ang) {
    cMatrix mtx;
    MtxInitRotY(mtx, ang);
    MtxMulVec(d, mtx, s);
}

void MtxMulVec(cVec &dst, const cMatrix &mtx, const cVec &src) {
    sceVu0ApplyMatrix(&dst.x, mtx, &src.x);
}

INCLUDE_ASM(func_001508F8);

INCLUDE_ASM(roomInit__5cVram);

INCLUDE_ASM(func_00150AA8);

INCLUDE_ASM(func_00150C10);

INCLUDE_ASM(func_00150D78);

INCLUDE_ASM(func_00150DC8);

INCLUDE_ASM(func_00150F68);

INCLUDE_ASM(func_00151168);

INCLUDE_ASM(getTex0__5cVrami);

INCLUDE_ASM(load__5cVramPCvi);

INCLUDE_ASM(getTexFileKind__FPUi);

INCLUDE_ASM(func_00151688);

INCLUDE_ASM(func_00151990);

INCLUDE_ASM(func_00151CC0);

INCLUDE_ASM(func_00151FA0);

INCLUDE_ASM(func_001522C0);

INCLUDE_ASM(searchTexNo__FPCUiUl);

INCLUDE_ASM(func_001523F8);

INCLUDE_ASM(func_00152428);
