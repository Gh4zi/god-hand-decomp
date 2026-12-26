/* 50.4%, 2,187 for 2,175 instructions, the whole flow is written, single differences not looked at yet; one call of ClothHitJoint too many (the last test of the collision:
   the game joins the two calls of it).
   pOther is one variable for the whole function, as in ClothInit. Needs pl00.h, string.h, rnd.h, cCollisionScroll.h, fpu.h. */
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

static inline void fixPos(PEN_INFO *p) {
    if (p->m_Fix & PEN_INFO::FIX) {
        p->m_Pos = p->m_FixPos;
    }
}

static inline cParts *getClothParts(cObj *obj, CLOTH_INFO *cloth, int no) {
    if (cloth->m_ppParts) {
        return cloth->m_ppParts[no];
    }
    return obj->getParts(no);
}

static inline bool isPlayer(cObj *obj) {
    return isIdInRange(obj->m_Id, 0x100, 0x1FF) && strcmp("pl00", ((cObjBase *)obj)->m_pClassName) == 0;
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
    cParts *pOther;
    u32 i;
    const u8 *parts;
    f32 length;
    if (!cloth->m_Num) {
        return;
    }
    f32 scale = obj->m_Scale.y;
    if (cloth->m_pBody) {
        scale = cloth->m_pBody->m_Scale.y;
    }
    f32 floor = obj->m_pPos->y;
    pParts = obj->getParts(0);
    if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
        cVec from;
        cVec to;
        cVec hit;
        to = *pParts->m_pPos;
        from = to;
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
        cloth->m_WindAng += fRand0_1() * 1.2f;
        cloth->m_WindAng = Adjust_theta(cloth->m_WindAng);
    }
    if (cloth->m_Flag & CLOTH_INFO::OWN_WIND) {
        cloth->m_WindAng += fRand0_1() * cloth->m_WindAngSpeed;
        cloth->m_WindAng = Adjust_theta(cloth->m_WindAng);
    }
    for (i = 0, parts = cloth->m_pParts; i < cloth->m_Num; i++, parts++) {
        pParts = getClothParts(obj, cloth, *parts);
        PEN_INFO *p = &pen[*parts];
        p->m_IsHit = 0;
    }
    if (!(cloth->m_Flag & CLOTH_INFO::NO_FOLLOW)) {
        dir.set(0.0f, 0.0f, 0.0f);
        cObj *body = cloth->m_pBody ? cloth->m_pBody : obj;
        if (isPlayer(body)) {
            dir = ((pl00 *)body)->field_0x650;
        }
        if (isPlayer(body)) {
            center = *body->m_pPos;
            blow = ((pl00 *)body)->field_0x674;
        }
        for (i = 0, parts = cloth->m_pParts; i < cloth->m_Num; i++, parts++) {
            pParts = getClothParts(obj, cloth, *parts);
            PEN_INFO *p = &pen[*parts];
            p->m_Pos += dir;
            p->m_PosOld = p->m_Pos;
            if (cloth->m_pGravity) {
                p->m_Speed.y -= cloth->m_pGravity[i];
            } else {
                p->m_Speed.y -= cloth->m_Gravity;
            }
            p->m_Pos += p->m_Speed;
            if (!(cloth->m_Flag & CLOTH_INFO::NO_WIND) && cloth->m_pWindScale) {
                f32 rate = 0.0f;
                if (cloth->m_pWindPhase) {
                    rate = capVu0Sin(Adjust_theta(cloth->m_WindAng + cloth->m_pWindPhase[i])) + 1.0f;
                    wind = Wind * rate;
                }
                if (cloth->m_pWindScale) {
                    wind = Wind * rate;
                    wind *= cloth->m_pWindScale[i];
                }
                p->m_Pos += wind;
            }
            if (cloth->m_Flag & CLOTH_INFO::OWN_WIND) {
                f32 rate = 0.0f;
                if (cloth->m_pWindPhase) {
                    rate = capVu0Sin(Adjust_theta(cloth->m_WindAng + cloth->m_pWindPhase[i])) + 1.0f;
                    wind = cloth->m_Wind * rate;
                }
                if (cloth->m_pWindScale) {
                    wind = cloth->m_Wind * rate;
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
                    away *= capVu0Sin(Adjust_theta(cloth->m_WindAng + cloth->m_pWindPhase[i])) + 0.8f;
                }
                p->m_Pos += away;
            }
            if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                f32 y = floor + p->m_Radius * scale;
                if (p->m_Pos.y < y) {
                    p->m_Pos.y = y;
                    if (cloth->m_pParent[i] < 0xFF) {
                        pOther = getClothParts(obj, cloth, cloth->m_pParent[i]);
                        PEN_INFO *pParent = &pen[cloth->m_pParent[i]];
                        if (p->m_Pos.x == pParent->m_Pos.x && p->m_Pos.z == pParent->m_Pos.z) {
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
            pParts = getClothParts(obj, cloth, *parts);
            PEN_INFO *p = &pen[*parts];
            if (p->m_Fix & PEN_INFO::FIX) {
                continue;
            }
            if (cloth->m_pParent[i] < 0xFF) {
                pOther = getClothParts(obj, cloth, cloth->m_pParent[i]);
                PEN_INFO *pParent = &pen[cloth->m_pParent[i]];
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
            f32 ang = capVu0Acos(sceVu0InnerProduct(dir, now));
            f32 limit = cloth->m_pAngleLimit[i];
            if (limit < ang && ang < 3.1315928f) {
                sceVu0OuterProduct(diff, dir, now);
                func_0015AF30(mtx, diff, V0001, ang * 0.2f + limit * 0.8f);
                capVu0ApplyMatrixXYZ(p->m_Pos, mtx, dir);
                p->m_Pos *= length;
                p->m_Pos += *pParts->m_pPos;
            }
        }
    }
    if (!(cloth->m_Flag & CLOTH_INFO::NO_LENGTH)) {
        u32 loop = 0;
        while (loop++ < cloth->m_LengthLoop) {
            for (i = 0, parts = cloth->m_pParts; i < cloth->m_Num; i++, parts++) {
                pParts = getClothParts(obj, cloth, *parts);
                PEN_INFO *p = &pen[*parts];
                if (!(cloth->m_Flag & CLOTH_INFO::NO_LINK)) {
                    if (cloth->m_pLink[2] && cloth->m_pLink[2][i] < 0xFF) {
                        pOther = getClothParts(obj, cloth, cloth->m_pLink[2][i]);
                        PEN_INFO *pLink = &pen[cloth->m_pLink[2][i]];
                        func_00107360(&p->m_Pos, &pLink->m_Pos, list);
                        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pLink, floor + p->m_Radius * scale);
                            if (pLink->m_Pos.y < floor) {
                                pLink->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pLink);
                    }
                    if (cloth->m_pLink[3] && cloth->m_pLink[3][i] < 0xFF) {
                        pOther = getClothParts(obj, cloth, cloth->m_pLink[3][i]);
                        PEN_INFO *pLink = &pen[cloth->m_pLink[3][i]];
                        func_00107360(&p->m_Pos, &pLink->m_Pos, list);
                        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pLink, floor + p->m_Radius * scale);
                            if (pLink->m_Pos.y < floor) {
                                pLink->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pLink);
                    }
                    if (cloth->m_pLink[0] && cloth->m_pLink[0][i] < 0xFF) {
                        pOther = getClothParts(obj, cloth, cloth->m_pLink[0][i]);
                        PEN_INFO *pLink = &pen[cloth->m_pLink[0][i]];
                        func_00107360(&p->m_Pos, &pLink->m_Pos, list);
                        diff = pLink->m_Pos - p->m_Pos;
                        length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                        diff *= (length * 0.5f - p->m_LinkLength[0] * scale) * cloth->m_LengthRate / length;
                        p->m_Pos += diff;
                        pLink->m_Pos -= diff;
                        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pLink, floor + p->m_Radius * scale);
                            if (pLink->m_Pos.y < floor) {
                                pLink->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pLink);
                    }
                    if (cloth->m_pLink[1] && cloth->m_pLink[1][i] < 0xFF) {
                        pOther = getClothParts(obj, cloth, cloth->m_pLink[1][i]);
                        PEN_INFO *pLink = &pen[cloth->m_pLink[1][i]];
                        func_00107360(&p->m_Pos, &pLink->m_Pos, list);
                        diff = pLink->m_Pos - p->m_Pos;
                        length = fpuSqrt(diff.x * diff.x + diff.y * diff.y + diff.z * diff.z);
                        diff *= (length * 0.5f - p->m_LinkLength[1] * scale) * cloth->m_LengthRate / length;
                        p->m_Pos += diff;
                        pLink->m_Pos -= diff;
                        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
                            onFloor(p, pLink, floor + p->m_Radius * scale);
                            if (pLink->m_Pos.y < floor) {
                                pLink->m_Pos.y = floor;
                            }
                        }
                        fixPos(p);
                        fixPos(pLink);
                    }
                }
                if (cloth->m_pParent[i] < 0xFF) {
                    pOther = getClothParts(obj, cloth, cloth->m_pParent[i]);
                    PEN_INFO *pParent = &pen[cloth->m_pParent[i]];
                    func_00107360(&p->m_Pos, &pParent->m_Pos, list);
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
                        isHit = func_00106BF8(&p->m_Pos, pParts->m_pPos, list);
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
        pParts = getClothParts(obj, cloth, *parts);
        PEN_INFO *p = &pen[*parts];
        PEN_INFO *pParent = 0;
        if (cloth->m_pParent[i] < 0xFF) {
            pOther = getClothParts(obj, cloth, cloth->m_pParent[i]);
            pParent = &pen[cloth->m_pParent[i]];
            *pParts->m_pPos = pParent->m_Pos;
        }
        if (!(cloth->m_Flag & CLOTH_INFO::NO_LENGTH_FIX)) {
            diff = p->m_Pos - *pParts->m_pPos;
            if (diff.x == 0.0f && diff.y == 0.0f && diff.z == 0.0f) {
                diff = p->m_Dir;
            } else {
                diff = diff.normalize();
            }
            diff *= p->m_Length[0] * scale;
            p->m_Pos = *pParts->m_pPos + diff;
        }
        int isHit;
        if (pParent) {
            if (cloth->m_Flag & CLOTH_INFO::COLLISION_LINE) {
                isHit = func_00106BF8(&p->m_Pos, &pParent->m_Pos, list);
            } else {
                isHit = ClothHitJoint(&p->m_Pos, &pParent->m_Pos, list);
            }
        } else {
            if (cloth->m_Flag & CLOTH_INFO::COLLISION_LINE) {
                isHit = func_00106BF8(&p->m_Pos, pParts->m_pPos, list);
            } else {
                isHit = ClothHitJoint(&p->m_Pos, pParts->m_pPos, list);
            }
        }
        if (isHit) {
            p->m_IsHit |= 1;
        }
        if (!(cloth->m_Flag & CLOTH_INFO::NO_FLOOR)) {
            onFloor(p, pParent, floor + p->m_Radius * scale);
        }
        fixPos(p);
        f32 damping;
        if (cloth->m_pDamping) {
            damping = cloth->m_pDamping[i];
        } else {
            damping = cloth->m_Damping;
        }
        if (p->m_IsHit & 1) {
            damping *= 0.3f;
        }
        p->m_Speed = p->m_Pos - p->m_PosOld;
        p->m_Speed *= damping;
        capVu0ApplyMatrixXYZ(dir, pParts->m_Mtx, p->m_Dir);
        dir = dir.normalize();
        now = p->m_Pos - *pParts->m_pPos;
        if (now.x == 0.0f && now.y == 0.0f && now.z == 0.0f) {
            now = p->m_Dir;
        } else {
            now = now.normalize();
        }
        diff = *pParts->m_pPos;
        f32 ang = capVu0Acos(sceVu0InnerProduct(dir, now));
        if (ang > 0.01f && ang < 3.1315928f) {
            sceVu0OuterProduct(dir, dir, now);
            func_0015AF30(mtx, dir, V0001, ang);
            MtxMultiply(pParts->m_Mtx, mtx, pParts->m_Mtx);
        }
        pParts->m_Mtx.m[3][0] = diff.x;
        pParts->m_Mtx.m[3][1] = diff.y;
        pParts->m_Mtx.m[3][2] = diff.z;
    }
}

