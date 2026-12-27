#include "cCollisionUnit.h"
#include "include_asm.h"

INCLUDE_ASM(checkSphereSphere__15cCollisionUtilsRC4cVecfT1f);

INCLUDE_ASM(checkSphereCapsule__15cCollisionUtilsRC4cVecfRC7cMatrixff);

INCLUDE_ASM(checkSphereCylinder__15cCollisionUtilsRC4cVecfRC7cMatrixff);

INCLUDE_ASM(checkSphereBox__15cCollisionUtilsRC4cVecfRC7cMatrixPC4cVec);

INCLUDE_ASM(func_002BB868);

INCLUDE_ASM(checkSphereRectbox__15cCollisionUtilsRC4cVecfRC7cMatrixT1);

INCLUDE_ASM(checkSphereLine__15cCollisionUtilsRC4cVecfRC7cMatrixT1);

INCLUDE_ASM(checkCapsuleCapsule__15cCollisionUtilsRC7cMatrixffT1ff);

INCLUDE_ASM(func_002BC0F8);

INCLUDE_ASM(checkCapsuleCylinder__15cCollisionUtilsRC7cMatrixffT1ff);

INCLUDE_ASM(checkCapsuleBox__15cCollisionUtilsRC7cMatrixffT1PC4cVec);

INCLUDE_ASM(func_002BC950);

INCLUDE_ASM(checkCapsuleRectbox__15cCollisionUtilsRC7cMatrixffT1RC4cVec);

INCLUDE_ASM(checkCapsuleLine__15cCollisionUtilsRC7cMatrixffT1RC4cVec);

INCLUDE_ASM(checkCapsulePoint__15cCollisionUtilsRC7cMatrixffRC4cVec);

INCLUDE_ASM(checkCylinderCylinder__15cCollisionUtilsRC7cMatrixffT1ff);

INCLUDE_ASM(checkCylinderBox__15cCollisionUtilsRC7cMatrixffT1PC4cVec);

INCLUDE_ASM(checkCylinderRectbox__15cCollisionUtilsRC7cMatrixffT1RC4cVec);

INCLUDE_ASM(checkCylinderLine__15cCollisionUtilsRC7cMatrixffT1RC4cVec);

INCLUDE_ASM(checkCylinderPoint__15cCollisionUtilsRC7cMatrixffRC4cVec);

INCLUDE_ASM(checkBoxBox__15cCollisionUtilsRC7cMatrixPC4cVecT1T2);

INCLUDE_ASM(checkBoxRectbox__15cCollisionUtilsRC7cMatrixPC4cVecT1RC4cVec);

/* never tested */
bool cCollisionUtils::checkBoxLine(const cMatrix &mtxA, const cVec *pCorner, const cMatrix &mtxB, const cVec &line) {
    return false;
}

bool cCollisionUtils::checkBoxPoint(const cMatrix &mtx, const cVec *pCorner, const cVec &pos) {
    return checkSphereBox(pos, 0.0f, mtx, pCorner);
}

INCLUDE_ASM(checkRectboxRectbox__15cCollisionUtilsRC7cMatrixRC4cVecT1T2);

/* never tested */
bool cCollisionUtils::checkRectboxLine(const cMatrix &mtxA, const cVec &size, const cMatrix &mtxB, const cVec &line) {
    return false;
}

INCLUDE_ASM(checkRectboxPoint__15cCollisionUtilsRC7cMatrixRC4cVecT2);
