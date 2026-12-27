/* 94.46%, 379 of 379 instructions.
   Two places are left. 1. &front: the game makes the address again behind the test `this != &o` of `from = ..` ($a0, then $s4), ours keeps it from the first call on ($s2); with the matrix `mtx.m` in place of `mtx` cured the same.
   Excluded: front.v, front, &front.x, a cast. 2. behind `angle = Adjust_theta(angle)` the game stores angle before it reads m_Now.m_pObj.
   Next: another form of the first use of front (a method that turns it?), angle through a reference. calcNormal begins with the same statements. */
/* none of the flags is set that take an object out of the game. GUESS: the name */
inline bool isInScene(const cObj *pObj) {
    if (!(pObj->m_ModelFlag & 0xE0000000)) {
        return true;
    }
    return false;
}

void cPlCamera::calcFixedAngle() {
    cMatrix mtx;
    cVec hit;
    if (field_0x518) {
        field_0x518--;
    }
    f32 rate = ((pl00 *)Getplayer())->field_0x15f0;
    cVec target;
    MtxInitRotVec(mtx, m_Now.m_pObj->m_Rot, 0);
    mtx.m[3][0] = m_Now.m_pObj->m_pPos->x;
    mtx.m[3][1] = m_Now.m_pObj->m_pPos->y;
    mtx.m[3][2] = m_Now.m_pObj->m_pPos->z;
    sceVu0ApplyMatrix(target, mtx.m, m_Now.m_Offset);
    m_Target.x = m_Target.x * rate + target.x * (1.0f - rate);
    m_Target.y = m_Target.y * rate + (target.y + m_AddHeight) * (1.0f - rate);
    m_Target.z = m_Target.z * rate + target.z * (1.0f - rate);
    cVec front;
    cVec from;
    front.x = 0.0f;
    front.y = 0.0f;
    front.z = 1.0f;
    sceVu0ApplyMatrix(front.v, Getplayer()->m_Mtx, front.v);
    f32 height = 0.0f;
    front.y = Getplayer()->m_pPos->y + 1.0f;
    from = *Getplayer()->m_pPos;
    from.y += 1.0f;
    if (g_CollScr.checkLine(from, front, &hit, NULL, 1, 0, NULL, 0, NULL, NULL, 0, NULL, true) != 1) {
        from.set(front.x, front.y, front.z);
        from.y = Getplayer()->m_pPos->y - 1.0f;
        if (ChkLine(front, from, &hit, NULL, 7, 0, NULL, 0, NULL, NULL, 0, NULL, true) == 1) {
            height = hit.y - Getplayer()->m_pPos->y;
        }
        height *= -1.5f;
    }
    m_AddHeightWall = m_AddHeightWall * 0.8f + height * 0.2f;
    cVec pos;
    cVec dist;
    cVec rot;
    static f32 angle = 0.0f;
    if (((pl00 *)Getplayer())->m_pTarget != NULL && isInScene(((pl00 *)Getplayer())->m_pTarget) == true) {
        f32 dest = Adjust_theta(m_Now.m_pObj->m_Rot.y + m_Now.m_Rot.y);
        angle += Turn_dest_dir(angle, dest, PI / 64.0f);
    } else {
        if (Sys.m_Pad[0].m_On & PAD_R1) {
            angle += 5.0f * (PI / 180.0f);
        }
        if (Sys.m_Pad[0].m_On & PAD_L1) {
            angle -= 5.0f * (PI / 180.0f);
        }
        if (Sys.m_Pad[0].m_Push & PAD_R3) {
            angle = Getplayer()->m_Rot.y;
        }
    }
    angle = Adjust_theta(angle);
    rot.x = Adjust_theta(m_Now.m_pObj->m_Rot.x + m_Now.m_Rot.x);
    rot.y = angle;
    rot.z = 0.0f;
    MtxInitRotVec(mtx, rot, 0);
    mtx.m[3][0] = target.x;
    mtx.m[3][1] = target.y;
    mtx.m[3][2] = target.z;
    dist.set(0.0f, 0.0f, -m_Now.m_Dist);
    sceVu0ApplyMatrix(pos, mtx.m, dist);
    m_Pos.x = m_Pos.x * rate + pos.x * (1.0f - rate);
    m_Pos.y = m_Pos.y * rate + (pos.y + m_AddHeightWall - m_AddHeight * 0.6f) * (1.0f - rate);
    m_Pos.z = m_Pos.z * rate + pos.z * (1.0f - rate);
    m_InterpUp = cVec(0.0f, 1.0f, 0.0f);
    cVec dir;
    cVec eye(*m_Now.m_pObj->m_pPos);
    eye.y += m_Now.m_Offset.y;
    cVec sub = m_Pos - m_Target;
    dir = sub;
    static f32 margin = 0.3f;
    f32 length = fpuSqrt(sub.x * sub.x + sub.y * sub.y + sub.z * sub.z);
    f32 scale = (length + margin) / length;
    dir.x *= scale;
    dir.y *= scale;
    dir.z *= scale;
    f32 fov = m_AddHeight * 15.0f + 31.0f;
    if (fov > 45.0f) {
        fov = 45.0f;
    }
    m_Fov = m_Fov * 0.9f + fov * 0.1f;
}
