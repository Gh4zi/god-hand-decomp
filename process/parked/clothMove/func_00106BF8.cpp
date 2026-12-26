/* 96.85%, 476 for 473 instructions. Keeps a whole joint (parent to pos) out of the balls. Stuck: which address leaves the loop: the game has V0001 in $fp and toHit in $s7,
   ours toHit in $fp and dir in $s7. Excluded: order of isHit, hit, num (this one is right), forms of the argument of capVu0Acos.
   Next idea: the last block (the arm with asinf) uses dir in another way: the game makes its address there anew, and copies it for the third argument. */
/* the head, the types and the static vector: src/clothMove.cpp */
int func_00106BF8(cVec *pos, cVec *parent, CLOTH_HIT_LIST *list) {
    cMatrix mtx;
    cVec line;
    cVec toHit;
    cVec dir;
    cVec axis;
    if (!list) {
        return 0;
    }
    line = *pos - *parent;
    f32 lengthSq = line.x * line.x + line.y * line.y + line.z * line.z;
    if (lengthSq == 0.0f) {
        return 0;
    }
    f32 lengthSqInv = 1.0f / lengthSq;
    f32 length = fpuSqrt(lengthSq);
    int isHit = 0;
    CLOTH_HIT *hit = list->m_pHit - 1;
    u32 num = list->m_Num;
    while (num--) {
        hit++;
        if (hit->m_Type != CLOTH_COLLISION::BALL) {
            continue;
        }
        dir.x = pos->x - hit->m_Pos[0];
        dir.y = pos->y - hit->m_Pos[1];
        dir.z = pos->z - hit->m_Pos[2];
        line.x = pos->x - parent->x;
        line.y = pos->y - parent->y;
        line.z = pos->z - parent->z;
        toHit.x = hit->m_Pos[0] - parent->x;
        toHit.y = hit->m_Pos[1] - parent->y;
        toHit.z = hit->m_Pos[2] - parent->z;
        f32 distanceSq = dir.x * dir.x + dir.y * dir.y + dir.z * dir.z;
        if (toHit.x == 0.0f && toHit.y == 0.0f && toHit.z == 0.0f) {
            toHit.y = 1.0f;
        }
        f32 toHitSq = toHit.x * toHit.x + toHit.y * toHit.y + toHit.z * toHit.z;
        if (toHitSq < hit->m_Radius * hit->m_Radius) {
            continue;
        }
        if (distanceSq > hit->m_Radius * hit->m_Radius) {
            if (toHitSq > (length + hit->m_Radius) * (length + hit->m_Radius)) {
                continue;
            }
            dir.x = hit->m_Pos[0] - parent->x;
            dir.y = hit->m_Pos[1] - parent->y;
            dir.z = hit->m_Pos[2] - parent->z;
            f32 rate = dir.x * line.x + dir.y * line.y + dir.z * line.z;
            rate *= lengthSqInv;
            if (rate < 0.0f || rate > 1.0f) {
                continue;
            }
            dir.x = line.x * rate + parent->x - hit->m_Pos[0];
            dir.y = line.y * rate + parent->y - hit->m_Pos[1];
            dir.z = line.z * rate + parent->z - hit->m_Pos[2];
            if (dir.x * dir.x + dir.y * dir.y + dir.z * dir.z > hit->m_Radius * hit->m_Radius) {
                continue;
            }
        }
        if (toHitSq - hit->m_Radius * hit->m_Radius > lengthSq) {
            cVec side;
            dir.x = hit->m_Pos[0] - parent->x;
            dir.y = hit->m_Pos[1] - parent->y;
            dir.z = hit->m_Pos[2] - parent->z;
            f32 radius = hit->m_Radius + 0.0001f;
            f32 distance = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
            f32 num = radius * radius - length * length - distance * distance;
            f32 den = length * -2.0f * distance;
            f32 ang = capVu0Acos(num / den);
            if (ang > 0.01f && ang < 3.1315928f) {
                side.x = pos->x - parent->x;
                side.y = pos->y - parent->y;
                side.z = pos->z - parent->z;
                sceVu0OuterProduct(axis, dir, side);
                func_0015AF30(mtx, axis, V0001, ang);
                dir = dir.normalize();
                dir.x *= length;
                dir.y *= length;
                dir.z *= length;
                sceVu0ApplyMatrix(dir, mtx, dir);
                pos->x = parent->x + dir.x;
                pos->y = parent->y + dir.y;
                pos->z = parent->z + dir.z;
            } else {
                dir = dir.normalize();
                dir.x *= radius;
                dir.y *= radius;
                dir.z *= radius;
                pos->x = hit->m_Pos[0] + dir.x;
                pos->y = hit->m_Pos[1] + dir.y;
                pos->z = hit->m_Pos[2] + dir.z;
            }
        } else {
            cVec end;
            toHitSq = fpuSqrt(toHitSq);
            f32 ang = asinf(hit->m_Radius / toHitSq) + 0.0001f;
            sceVu0OuterProduct(axis, toHit, line);
            func_0015AF30(mtx, axis, V0001, ang);
            dir = toHit.normalize();
            dir.x *= length;
            dir.y *= length;
            dir.z *= length;
            capVu0ApplyMatrixXYZ(dir, mtx, dir);
            end.x = parent->x + dir.x;
            end.y = parent->y + dir.y;
            end.z = parent->z + dir.z;
            *pos = end;
        }
        isHit = 1;
    }
    return isHit;
}

