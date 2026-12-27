/* 98.99%, 2,175 for 2,175 instructions. Two places are left, 26 rows; everything else, all saved registers and all places on the stack are right.
   1. Loop 2, the floor (0x8a0 to 0x9a8): pUpper gets $v0, needs $v1; the rows behind it only follow from that (the reload registers go round $v0, $v1, $a0, $a1).
      Excluded: pParent in its place ($s2, and then &cloth->m_Wind has no $s2), pen[no] written out, a reference, a cVec *, set in both arms, first value 0, an inline function.
   2. Loop 3, MtxInitRotAxis (0xe34): the game has %hi(V0001) moved out of the loop and made again (`lui $v0`). The second run of the loop pass needs a life of 5 for it (61 * 5 >= 280), ours has 4:
      one more instruction between the `lui` and the use, which vanishes later: something in the fourth argument. With the whole sum as the argument the `lui` is right, but the sum then stands behind the call.
   Proven: one `ang` for the whole function (the wind, the push of the player, both angles: $f22), one `rate` (limit of the angle, damping: $f20), one `length` ($f21); isHit tested in each of the four arms at the end;
   in the last loop p is worked out once, in loops 1 to 4 twice (else 160 is taken out of the loop or not); vu0AddVectorXYZ for `dir` (life 3; += has 5 and is moved);
   the copy of m_Dir to diff through an inline function (one block note more: life 7, moved). permute.py found nothing in 6 minutes.
   Needs pl00.h, string.h, rnd.h, cCollisionScroll.h, fpu.h, and in the head: static f32 WindAngSpeed = 1.2f; (0x3bc7c8, only read here). */
/* the head, the types and the static vector: src/clothMove.cpp */
/* the joint is lifted to the floor */
static inline void onFloor(PEN_INFO *p, PEN_INFO *pParent, f32 floor) {
    if (p->m_Pos.y < floor) {
        p->m_Pos.y = floor;
        if (pParent && p->m_Pos.x == pParent->m_Pos.x && p->m_Pos.z == pParent->m_Pos.z) {
            p->m_Pos.x += fRand1_1();
            p->m_Pos.z += fRand1_1();
        }
    }
}

static inline void getDir(cVec &dir, PEN_INFO *p) {
    dir = p->m_Dir;
}

static inline void fixPos(PEN_INFO *p) {
    if (p->m_Fix & PEN_INFO::FIX) {
        p->m_Pos = p->m_FixPos;
    }
}

void ClothMove(cObj *obj, CLOTH_INFO *cloth, PEN_INFO *pen) {
    cMatrix mtx;
    cVec diff;
    cVec wind;
    cVec dir;
    cVec now;
    cVec center;
    f32 blow = 0.0f;
    cParts *pParts;
    PEN_INFO *pParent;
    PEN_INFO *p;
    cParts *pOther;
    u32 i;
    u8 no;
    const u8 *parts;
    f32 length;
    f32 ang;
    f32 rate;
    if (!cloth->m_Num) {
        return;
    }
    f32 scale = obj->m_Scale.y;
    if (cloth->m_pBody) {
        scale = cloth->m_pBody->m_Scale.y;
    }
    f32 floor = obj->m_pPos->y;
    cParts *pRoot = obj->getParts(0);
    pParts = pRoot;
    if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
        cVec from;
        cVec to;
        cVec hit;
        from = to = *pParts->m_pPos;
        from.y += 0.5f;
        to.y -= 10.0f;
        if (ChkLine(from, to, &hit, 0, 2, 0x400, 0, 0, 0, 0, 0, 0, true) == 1) {
            floor = hit.y + 0.03f;
        }
    }
    if (obj->field_0x2f0 & 1) {
        ClothReset(obj, cloth, pen);
    }
    CLOTH_HIT_LIST *list = 0;
    if (!(cloth->m_Flag & CLOTH_INFO::NO_COLLISION)) {
        cObj *body = obj;
        if (cloth->m_pBody && cloth->m_CollisionNum) {
            body = cloth->m_pBody;
        }
        list = ClothMakeHitList(body, cloth->m_pCollision, cloth->m_CollisionNum);
    }
    if (!(cloth->m_Flag & CLOTH_INFO::NO_WIND)) {
        cloth->m_WindAng += fRand0_1() * WindAngSpeed;
        cloth->m_WindAng = Adjust_theta(cloth->m_WindAng);
    }
    if (cloth->m_Flag & CLOTH_INFO::OWN_WIND) {
        cloth->m_WindAng += fRand0_1() * cloth->m_WindAngSpeed;
        cloth->m_WindAng = Adjust_theta(cloth->m_WindAng);
    }
    for (i = 0, parts = cloth->m_pParts; i < cloth->m_Num; i++, parts++) {
        if (cloth->m_ppParts) {
            pParts = cloth->m_ppParts[*parts];
        } else {
            pParts = obj->getParts(*parts);
            p = &pen[*parts];
        }
        p = &pen[*parts];
        p->m_IsHit = 0;
    }
    if (!(cloth->m_Flag & CLOTH_INFO::NO_FOLLOW)) {
        dir.set(0.0f, 0.0f, 0.0f);
        cObj *body = cloth->m_pBody ? cloth->m_pBody : obj;
        if (isIdInRange(body->m_Id, 0x100, 0x1FF) && strcmp("pl00", ((cObjBase *)body)->m_pClassName) == 0) {
            dir = ((pl00 *)body)->field_0x650;
        }
        if (isIdInRange(body->m_Id, 0x100, 0x1FF) && strcmp("pl00", ((cObjBase *)body)->m_pClassName) == 0) {
            center = *body->m_pPos;
            blow = ((pl00 *)body)->field_0x674;
        }
        for (i = 0, parts = cloth->m_pParts; i < cloth->m_Num; i++, parts++) {
            if (cloth->m_ppParts) {
                pParts = cloth->m_ppParts[*parts];
            } else {
                pParts = obj->getParts(*parts);
                p = &pen[*parts];
            }
            p = &pen[*parts];
            vu0AddVectorXYZ(p->m_Pos.v, dir.v);
            p->m_PosOld = p->m_Pos;
            if (cloth->m_pGravity) {
                p->m_Speed.y -= cloth->m_pGravity[i];
            } else {
                p->m_Speed.y -= cloth->m_Gravity;
            }
            p->m_Pos += p->m_Speed;
            if (!(cloth->m_Flag & CLOTH_INFO::NO_WIND) && cloth->m_pWindScale) {
                ang = 0.0f;
                if (cloth->m_pWindPhase) {
                    ang = capVu0Sin(Adjust_theta(cloth->m_WindAng + cloth->m_pWindPhase[i])) + 1.0f;
                    wind = Wind * ang;
                }
                if (cloth->m_pWindScale) {
                    wind = Wind * ang;
                    wind *= cloth->m_pWindScale[i];
                }
                p->m_Pos += wind;
            }
            if (cloth->m_Flag & CLOTH_INFO::OWN_WIND) {
                ang = 0.0f;
                if (cloth->m_pWindPhase) {
                    ang = capVu0Sin(Adjust_theta(cloth->m_WindAng + cloth->m_pWindPhase[i])) + 1.0f;
                    wind = cloth->m_Wind * ang;
                }
                if (cloth->m_pWindScale) {
                    wind = cloth->m_Wind * ang;
                    wind *= cloth->m_pWindScale[i];
                }
                p->m_Pos += wind;
            }
            if (blow > 0.0f) {
                cVec away;
                away = p->m_Pos - center;
                away.y = 0.0f;
                away = away.normalize();
                away *= blow;
                if (cloth->m_pWindPhase) {
                    ang = capVu0Sin(Adjust_theta(cloth->m_WindAng + cloth->m_pWindPhase[i])) + 0.8f;
                    away *= ang;
                }
                p->m_Pos += away;
            }
            if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                f32 y = floor + p->m_Radius * scale;
                if (p->m_Pos.y < y) {
                    p->m_Pos.y = y;
                    no = cloth->m_pParent[i];
                    if (no < 0xFF) {
                        if (cloth->m_ppParts) {
                            cloth->m_ppParts[no];
                        } else {
                            obj->getParts(no);
                        }
                        PEN_INFO *pUpper = &pen[no];
                        if (p->m_Pos.x == pUpper->m_Pos.x && p->m_Pos.z == pUpper->m_Pos.z) {
                            p->m_Pos.x += fRand1_1();
                            p->m_Pos.z += fRand1_1();
                        }
                    }
                }
            }
            fixPos(p);
        }
    }
    if (!(cloth->m_Flag & CLOTH_INFO::NO_ANGLE_LIMIT) && cloth->m_pAngleLimit) {
        for (i = 0, parts = cloth->m_pParts; i < cloth->m_Num; i++, parts++) {
            if (cloth->m_ppParts) {
                pParts = cloth->m_ppParts[*parts];
            } else {
                cParts *pOwn = obj->getParts(*parts);
                pParts = pOwn;
                p = &pen[*parts];
            }
            p = &pen[*parts];
            if (p->m_Fix & PEN_INFO::FIX) {
                continue;
            }
            no = cloth->m_pParent[i];
            if (no < 0xFF) {
                if (cloth->m_ppParts) {
                    pOther = cloth->m_ppParts[no];
                } else {
                    pOther = obj->getParts(no);
                }
                pParent = &pen[no];
                *pParts->m_pPos = pParent->m_Pos;
                dir = pParent->m_Pos - *pOther->m_pPos;
                if (dir.x == 0.0f && dir.y == 0.0f && dir.z == 0.0f) {
                    dir = p->m_Dir;
                } else {
                    dir = dir.normalize();
                }
            } else {
                capVu0ApplyMatrixXYZ(dir, pParts->m_Mtx, p->m_Dir);
                dir = dir.normalize();
            }
            now = p->m_Pos - *pParts->m_pPos;
            length = fpuSqrt(now.x * now.x + now.y * now.y + now.z * now.z);
            if (now.x == 0.0f && now.y == 0.0f && now.z == 0.0f) {
                now = p->m_Dir;
            } else {
                now = now.normalize();
            }
            ang = capVu0Acos(sceVu0InnerProduct(dir, now));
            rate = cloth->m_pAngleLimit[i];
            if (rate < ang && ang < 3.1315928f) {
                rate = ang * 0.2f + rate * 0.8f;
                sceVu0OuterProduct(diff, dir, now);
                MtxInitRotAxis(mtx, diff, *(cVec *)V0001, rate);
                capVu0ApplyMatrixXYZ(p->m_Pos, mtx, dir);
                p->m_Pos *= length;
                p->m_Pos += *pParts->m_pPos;
            }
        }
    }
    if (!(cloth->m_Flag & CLOTH_INFO::NO_LENGTH)) {
        for (u32 loop = 0; loop < cloth->m_LengthLoop; loop++) {
            for (i = 0, parts = cloth->m_pParts; i < cloth->m_Num; i++, parts++) {
                if (cloth->m_ppParts) {
                    pParts = cloth->m_ppParts[*parts];
                } else {
                    cParts *pOwn = obj->getParts(*parts);
                    pParts = pOwn;
                    p = &pen[*parts];
                }
                p = &pen[*parts];
                if (!(cloth->m_Flag & CLOTH_INFO::NO_LINK)) {
                    if (cloth->m_pLink[2] && (no = cloth->m_pLink[2][i]) < 0xFF) {
                        if (cloth->m_ppParts) {
                            pOther = cloth->m_ppParts[no];
                        } else {
                            pOther = obj->getParts(no);
                        }
                        pParent = &pen[no];
                        ClothHitLink(&p->m_Pos, &pParent->m_Pos, list);
                        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pParent, floor + p->m_Radius * scale);
                            if (pParent->m_Pos.y < floor) {
                                pParent->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pParent);
                    }
                    if (cloth->m_pLink[3] && (no = cloth->m_pLink[3][i]) < 0xFF) {
                        if (cloth->m_ppParts) {
                            pOther = cloth->m_ppParts[no];
                        } else {
                            pOther = obj->getParts(no);
                        }
                        pParent = &pen[no];
                        ClothHitLink(&p->m_Pos, &pParent->m_Pos, list);
                        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pParent, floor + p->m_Radius * scale);
                            if (pParent->m_Pos.y < floor) {
                                pParent->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pParent);
                    }
                    if (cloth->m_pLink[0] && (no = cloth->m_pLink[0][i]) < 0xFF) {
                        if (cloth->m_ppParts) {
                            pOther = cloth->m_ppParts[no];
                        } else {
                            pOther = obj->getParts(no);
                        }
                        pParent = &pen[no];
                        ClothHitLink(&p->m_Pos, &pParent->m_Pos, list);
                        diff = pParent->m_Pos - p->m_Pos;
                        length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                        diff *= (length * 0.5f - p->m_LinkLength[0] * scale) * cloth->m_LengthRate / length;
                        p->m_Pos += diff;
                        pParent->m_Pos -= diff;
                        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pParent, floor + p->m_Radius * scale);
                            if (pParent->m_Pos.y < floor) {
                                pParent->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pParent);
                    }
                    if (cloth->m_pLink[1] && (no = cloth->m_pLink[1][i]) < 0xFF) {
                        if (cloth->m_ppParts) {
                            pOther = cloth->m_ppParts[no];
                        } else {
                            pOther = obj->getParts(no);
                        }
                        pParent = &pen[no];
                        ClothHitLink(&p->m_Pos, &pParent->m_Pos, list);
                        diff = pParent->m_Pos - p->m_Pos;
                        length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                        diff *= (length * 0.5f - p->m_LinkLength[1] * scale) * cloth->m_LengthRate / length;
                        p->m_Pos += diff;
                        pParent->m_Pos -= diff;
                        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pParent, floor + p->m_Radius * scale);
                            if (pParent->m_Pos.y < floor) {
                                pParent->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pParent);
                    }
                }
                no = cloth->m_pParent[i];
                if (no < 0xFF) {
                    if (cloth->m_ppParts) {
                        pOther = cloth->m_ppParts[no];
                    } else {
                        pOther = obj->getParts(no);
                    }
                    pParent = &pen[no];
                    ClothHitLink(&p->m_Pos, &pParent->m_Pos, list);
                    diff = pParent->m_Pos - p->m_Pos;
                    length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                    diff *= (length - p->m_Length[0] * scale) * 0.5f * cloth->m_LengthRate / length;
                    p->m_Pos += diff;
                    pParent->m_Pos -= diff;
                    if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                        onFloor(p, pParent, floor + p->m_Radius * scale);
                        if (pParent->m_Pos.y < floor) {
                            pParent->m_Pos.y = floor;
                        }
                    }
                    fixPos(p);
                    fixPos(pParent);
                } else {
                    int isHit;
                    if (cloth->m_Flag & CLOTH_INFO::COLLISION_LINE) {
                        isHit = ClothHitLine(&p->m_Pos, pParts->m_pPos, list);
                    } else {
                        isHit = ClothHitJoint(&p->m_Pos, pParts->m_pPos, list);
                    }
                    if (isHit) {
                        p->m_IsHit |= 1;
                    }
                    diff = *pParts->m_pPos - p->m_Pos;
                    length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                    diff *= (length - p->m_Length[0] * scale) * 0.5f * cloth->m_LengthRate / length;
                    p->m_Pos += diff;
                    if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                        onFloor(p, 0, floor + p->m_Radius * scale);
                    }
                    fixPos(p);
                }
            }
        }
    }
    for (i = 0, parts = cloth->m_pParts; i < cloth->m_Num; i++, parts++) {
        if (cloth->m_ppParts) {
            pParts = cloth->m_ppParts[*parts];
        } else {
            cParts *pOwn = obj->getParts(*parts);
            pParts = pOwn;
        }
        p = &pen[*parts];
        pParent = 0;
        no = cloth->m_pParent[i];
        if (no < 0xFF) {
            if (cloth->m_ppParts) {
                pOther = cloth->m_ppParts[no];
            } else {
                pOther = obj->getParts(no);
            }
            pParent = &pen[no];
            *pParts->m_pPos = pParent->m_Pos;
        }
        if (!(cloth->m_Flag & CLOTH_INFO::NO_LENGTH_FIX)) {
            diff = p->m_Pos - *pParts->m_pPos;
            if (diff.x == 0.0f && diff.y == 0.0f && diff.z == 0.0f) {
                getDir(diff, p);
            } else {
                diff = diff.normalize();
            }
            diff *= p->m_Length[0] * scale;
            p->m_Pos = *pParts->m_pPos + diff;
        }
        if (pParent) {
            if (cloth->m_Flag & CLOTH_INFO::COLLISION_LINE) {
                if (ClothHitLine(&p->m_Pos, &pParent->m_Pos, list)) {
                    p->m_IsHit |= 1;
                }
            } else {
                if (ClothHitJoint(&p->m_Pos, &pParent->m_Pos, list)) {
                    p->m_IsHit |= 1;
                }
            }
        } else {
            if (cloth->m_Flag & CLOTH_INFO::COLLISION_LINE) {
                if (ClothHitLine(&p->m_Pos, pParts->m_pPos, list)) {
                    p->m_IsHit |= 1;
                }
            } else {
                if (ClothHitJoint(&p->m_Pos, pParts->m_pPos, list)) {
                    p->m_IsHit |= 1;
                }
            }
        }
        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
            onFloor(p, pParent, floor + p->m_Radius * scale);
        }
        fixPos(p);
        if (cloth->m_pDamping) {
            rate = cloth->m_pDamping[i];
        } else {
            rate = cloth->m_Damping;
        }
        if (p->m_IsHit & 1) {
            rate *= 0.3f;
        }
        p->m_Speed = p->m_Pos - p->m_PosOld;
        p->m_Speed *= rate;
        capVu0ApplyMatrixXYZ(dir, pParts->m_Mtx, p->m_Dir);
        dir = dir.normalize();
        now = p->m_Pos - *pParts->m_pPos;
        if (now.x == 0.0f && now.y == 0.0f && now.z == 0.0f) {
            now = p->m_Dir;
        } else {
            now = now.normalize();
        }
        diff = *pParts->m_pPos;
        ang = capVu0Acos(sceVu0InnerProduct(dir, now));
        if (ang > 0.01f && ang < 3.1315928f) {
            sceVu0OuterProduct(dir, dir, now);
            MtxInitRotAxis(mtx, dir, *(cVec *)V0001, ang);
            MtxMultiply(pParts->m_Mtx, mtx, pParts->m_Mtx);
        }
        pParts->m_Mtx.m[3][0] = diff.x;
        pParts->m_Mtx.m[3][1] = diff.y;
        pParts->m_Mtx.m[3][2] = diff.z;
    }
}
