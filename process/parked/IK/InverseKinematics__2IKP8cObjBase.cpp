/* 92.21%, 456 of 462 instructions; all operations are there. Its includes stand in src/IK.cpp but for fpu.h (fpuAbs).
   Three places are left:
   1. ~0x200000 for pEnd->m_PartsFlag: the game takes it out of the loop (sp+0x104), ours loads it at its place. Excluded: an inline function, a local, the statement in both arms of the last if.
   2. hit, from, to: the game copies &target ($v1) to $v0 for the second copy only.
   3. the lift is in $f3 (first load of hit.y), ours $f5 or $f1. Excluded: one, two or three statements; min() with maxF() is worse than limit2().
   Next: 1 first (a second user of the constant in the loop, or a helper of cParts that clears flags); the stack slots 0xF8 to 0x104 follow from it. */
void IK::InverseKinematics(cObjBase *obj) {
    cMatrix inv;
    cVec move = *obj->m_pPos - obj->m_PosOld;
    for (cParts *pFirst = obj->m_pNext; pFirst; pFirst = pFirst->m_pNext) {
        if (isFlag(pFirst->m_PartsFlag, 0x2000) && isFlagClear(pFirst->m_PartsFlag, 0x1000) && isFlag(pFirst->m_PartsFlag, 0x400000)) {
            pFirst->m_PartsFlag &= ~0x400000;
            cParts *pSecond = pFirst->m_pNext;
            cParts *pEnd = pSecond->m_pNext;
            cVec target;
            if (pEnd->m_PartsFlag & 0x200000) {
                sceVu0ApplyMatrix(target, obj->m_Mtx, *pEnd->m_pLocalPos);
            } else {
                target = (pFirst->m_PartsFlag & 0x4000) ? *pEnd->m_pNext->m_pPos : *pEnd->m_pPos;
            }
            if (bitCk(Sys.m_Flag58c, 0)) {
                drawLocator(obj->m_Mtx, 0.3f);
                Circle_line2(target, 0.1f, 0x809314FF, true, 1);
            }
            if (obj->field_0x258 >= 0) {
                int isHit;
                {
                    cVec hit(target);
                    cVec from(target);
                    cVec to(target);
                    from.y = to.y = obj->m_pPos->y;
                    from.y += (pFirst->m_Length + pSecond->m_Length) * 0.6f;
                    to.y -= field_0x00 * pSecond->m_WorldScale.y + pEnd->m_pLocalPos->y * obj->m_Scale.y;
                    isHit = ChkLine(from, to, &hit, NULL, 2, 0, NULL, 0, NULL, NULL, 0, NULL, true);
                    if (bitCk(Sys.m_Flag58c, 0)) {
                        Circle_line2(hit, 0.15f, 0x8000FFFF, true, 1);
                        drawArrow3D(hit, hit + cVec(0.0f, pEnd->m_pLocalPos->y, 0.0f), 0.0f, 0x8000FFFF);
                    }
                    if (!(obj->field_0x258 & 0x40000000)) {
                        f32 lift = hit.y - target.y;
                        lift += pEnd->m_pLocalPos->y * obj->m_Scale.y;
                        lift -= pFirst->m_FootLift;
                        if (fpuAbs(move.y) <= 0.01f) {
                            if (lift >= 0.0f) {
                                lift *= 0.28f;
                            } else {
                                lift *= 0.7f;
                            }
                        }
                        pFirst->m_FootLift += limit2(lift, -0.3f, 0.15f);
                        target.y += pFirst->m_FootLift - pEnd->m_pLocalPos->y * obj->m_Scale.y;
                    } else {
                        target.y = hit.y;
                        pFirst->m_FootLift = 0.0f;
                    }
                }
                if (isHit) {
                    cVec foot;
                    foot.x = target.x;
                    foot.y = target.y + pEnd->m_pLocalPos->y * obj->m_Scale.y;
                    foot.z = target.z;
                    if (target.y < target.y + pEnd->m_pLocalPos->y) {
                        target.y = foot.y;
                    }
                }
            }
            if (bitCk(Sys.m_Flag58c, 0)) {
                Circle_line2(target, 0.2f, 0x80FFBF00, true, 1);
            }
            if (pFirst->m_PartsFlag & 0x4000) {
                placeHand(obj, pEnd, target);
            } else {
                sceVu0MulMatrix(pEnd->m_Mtx, obj->m_Mtx, pEnd->m_LocalMtx);
                *pEnd->m_pPos = target;
                sceVu0InversMatrix(inv, pEnd->m_pParentParts->m_Mtx);
                sceVu0MulMatrix(pEnd->m_LocalMtx, inv, pEnd->m_Mtx);
            }
            bendTwoParts(pFirst, pSecond, pEnd);
            sceVu0InversMatrix(inv, pFirst->m_pParentParts->m_Mtx);
            cVec pos(*pFirst->m_pLocalPos);
            sceVu0MulMatrix(pFirst->m_LocalMtx, inv, pFirst->m_Mtx);
            *pFirst->m_pLocalPos = pos;
            MtxGetRotVec(pFirst->m_Rot, pFirst->m_LocalMtx, 0);
            pFirst->calcLocalMtx();
            sceVu0InversMatrix(inv, pSecond->m_pParentParts->m_Mtx);
            pos = *pSecond->m_pLocalPos;
            sceVu0MulMatrix(pSecond->m_LocalMtx, inv, pSecond->m_Mtx);
            *pSecond->m_pLocalPos = pos;
            MtxGetRotVec(pSecond->m_Rot, pSecond->m_LocalMtx, 0);
            pSecond->calcLocalMtx();
            if (pFirst->m_PartsFlag & 0x4000) {
                cVec hand = pSecond->m_InvBasePos - pEnd->m_InvBasePos;
                sceVu0ApplyMatrix(hand, pEnd->m_pParentParts->m_Mtx, hand);
                *pEnd->m_pPos = hand;
                pEnd->m_pPos->w = 1.0f;
                sceVu0InversMatrix(inv, pEnd->m_pParentParts->m_Mtx);
                sceVu0MulMatrix(pEnd->m_LocalMtx, inv, pEnd->m_Mtx);
                MtxGetRotVec(pEnd->m_Rot, pEnd->m_LocalMtx, 0);
                pEnd->calcLocalMtx();
            } else {
                sceVu0InversMatrix(inv, pEnd->m_pParentParts->m_Mtx);
                sceVu0MulMatrix(pEnd->m_LocalMtx, inv, pEnd->m_Mtx);
            }
            pEnd->m_PartsFlag &= ~0x200000;
            if (pFirst->m_PartsFlag & 0x4000) {
                cParts *pHand = pEnd->m_pNext;
                pHand->calcLocalMtx();
                pHand->calcWorldMtx(obj->m_ModelFlag);
            }
        }
    }
}
