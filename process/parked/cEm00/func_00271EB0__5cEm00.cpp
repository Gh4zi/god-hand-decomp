/* 90.5%, the same 431 instructions. He is pushed into a wall: 0 no wall, 1 hurt by it, 2 the wall has the flag 2 (he goes through or falls over it).
   Stuck: the address of mtx. The game keeps it in $s3 for MtxInitRotY only and computes it again for both `*= mtx`; ours uses the saved one three times, so $s2 to $s7 move.
   In isNearR409Hole the game stores z, x, y straight to the stack, ours through the pointer of pos. Excluded: every order of x, y, z, set(), a constructor, the nested call in MtxInitRotY.
   Next: another type for the matrix in one of the uses; the ray (line and mtx) made by an inline function. */
static inline int isSaveFlag(u32 flag) { return (CoreSave.m_pSave->m_Flag & flag) != 0; }

/* GUESS: the name; the hole in the floor of the room r409, he is pushed over its edge */
static inline int isNearR409Hole(cEm00 *pEm) {
    cVec pos;
    int ret = 0;

    if (Sys.m_RoomNo == 0x409 && isSaveFlag(0x8000)) {
        pos.z = -4.0f;
        pos.y = -17.0f;
        pos.x = -33.0f;
        f32 distSq = capVu0MagnitudeSqXZ(pos, *pEm->m_pPos);
        if (distSq > 56.25f && distSq < 144.0f) {
            ret = 1;
        }
    }
    return ret;
}

int cEm00::func_00271EB0() {
    cVec move;
    cVec normal;
    cVec line[2];
    cMatrix mtx;
    f32 ang;
    f32 angAbs;
    f32 length;
    AK_HIT_INFO *pInfo;

    move = *m_pPos - m_PosOld;
    ang = capVu0Atan2(move.x, move.z);
    MtxInitRotY(mtx, ang);
    angAbs = Turn_dest_dir(m_Rot.y, ang, PI);
    angAbs = absF(angAbs);
    switch (field_0x564) {
    default:
        length = 0.7f;
        break;
    case OBJ_ID_EM64:
        if (angAbs < PI / 2.0f) {
            length = 4.0f;
        } else {
            length = 2.0f;
        }
        break;
    case OBJ_ID_EM65:
        if (angAbs < PI / 2.0f) {
            length = 2.0f;
        } else {
            length = 4.0f;
        }
        break;
    }
    line[0] = m_PosOld;
    line[0].y += 0.8f;
    line[1].x = 0.3f;
    line[1].y = 0.8f;
    line[1].z = length * m_Scale.z;
    line[1] *= mtx;
    line[1] += *m_pPos;
    if (ChkLine(line[0], line[1], 0, &normal, 1, 0x124, &pInfo, 1, 0, 0, 0, 0, true)) {
        if (pInfo->m_Flag & 2) {
            m_Rot.y = capVu0Atan2(normal.x, normal.z) + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
            field_0x1710 = 0.5f;
            setRno(this, 1, 3, 0, 1);
            if (field_0x564 == OBJ_ID_EM23) {
                field_0x1710 = 0.0f;
                m_Rno2 = 2;
            }
            Snd.SeCall(SE_BLK_2, 0x107, *this, 0, 0, 0, 0);
            return 2;
        }
        if (isNearR409Hole(this)) {
            decHp(100, 0, 1, 0);
            m_Rot.y = capVu0Atan2(normal.x, normal.z) + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
            SetEffectPos((eEffDataType)0, (eEffId)0x57, 0, *m_pPos, 1.0f, -1);
            Snd.SeCall(SE_BLK_2, 0xD2, *m_pPos, 0, 0);
            Snd.SeCall(SE_BLK_2, 0xD3, *m_pPos, 0, 0);
            m_MutekiTime = 15.0f;
            setRno(this, 1, 3, 0, 2);
            return 1;
        }
        decHp(10, 0, 1, 0);
        if (angAbs < PI / 2.0f) {
            setRno(this, 1, 4, 2, 1);
        } else {
            setRno(this, 1, 4, 2, 0);
        }
        return 1;
    }
    line[1].x = -0.3f;
    line[1].y = 0.8f;
    line[1].z = length * m_Scale.z;
    line[1] *= mtx;
    line[1] += *m_pPos;
    if (ChkLine(line[0], line[1], 0, &normal, 1, 0x124, &pInfo, 1, 0, 0, 0, 0, true)) {
        if (pInfo->m_Flag & 2) {
            m_Rot.y = capVu0Atan2(normal.x, normal.z) + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
            field_0x1710 = 0.5f;
            setRno(this, 1, 3, 0, 1);
            if (field_0x564 == OBJ_ID_EM23) {
                field_0x1710 = 0.0f;
                m_Rno2 = 2;
            }
            Snd.SeCall(SE_BLK_2, 0x107, *this, 0, 0, 0, 0);
            return 2;
        }
        if (isNearR409Hole(this)) {
            decHp(100, 0, 1, 0);
            m_Rot.y = capVu0Atan2(normal.x, normal.z) + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
            SetEffectPos((eEffDataType)0, (eEffId)0x57, 0, *m_pPos, 1.0f, -1);
            Snd.SeCall(SE_BLK_2, 0xD2, *m_pPos, 0, 0);
            Snd.SeCall(SE_BLK_2, 0xD3, *m_pPos, 0, 0);
            m_MutekiTime = 15.0f;
            setRno(this, 1, 3, 0, 2);
            return 1;
        }
        decHp(10, 0, 1, 0);
        if (angAbs < PI / 2.0f) {
            setRno(this, 1, 4, 2, 1);
        } else {
            setRno(this, 1, 4, 2, 0);
        }
        return 1;
    }
    return 0;
}
