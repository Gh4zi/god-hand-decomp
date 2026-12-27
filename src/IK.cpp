#include "IK.h"
#include "include_asm.h"
#include "mesh.h"

INCLUDE_ASM(setMotion__2IKP8cObjBaseP11MOTION_DATA);

INCLUDE_ASM(InverseKinematics__2IKP8cObjBase);

INCLUDE_ASM(func_00153158);

INCLUDE_ASM(func_00153808);

INCLUDE_ASM(Trans_Clipmatrix_set__Fv);

INCLUDE_ASM(func_00153B00);

INCLUDE_ASM(func_00154240);

INCLUDE_ASM(func_00154A90);

INCLUDE_ASM(func_00154DA0);

INCLUDE_ASM(func_00154E98);

INCLUDE_ASM(func_00155138);

INCLUDE_ASM(func_001551C0);

INCLUDE_ASM(func_001551E0);

INCLUDE_ASM(func_00155248);

INCLUDE_ASM(func_001552D0);

INCLUDE_ASM(func_001552F0);

INCLUDE_ASM(func_00155358);

INCLUDE_ASM(func_00155678);

INCLUDE_ASM(func_00155800);

INCLUDE_ASM(func_00155AE8);

INCLUDE_ASM(setModelRefTag__FP6cModelii);

INCLUDE_ASM(func_00155C68);

INCLUDE_ASM(setMeshTestReg__FP4MESHUli);

void setMeshAlphaReg(MESH *pMesh, unsigned long alpha, int context) {
    pMesh->m_Gs[context].alpha = alpha;
}

INCLUDE_ASM(func_00155DC8);

INCLUDE_ASM(func_001563D0);
