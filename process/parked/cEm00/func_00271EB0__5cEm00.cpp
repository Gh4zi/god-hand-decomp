/* 97.45%, the same 431 instructions, 14 other registers. He is pushed into a wall: 0 no wall, 1 hurt by it, 2 the wall has the flag 2 (he goes through or falls over it).
   Decided: the test for the hole of r409 stands in the function itself, `cVec pos` in the block of the `if` (an inline function gives the wrong stores); m_MutekiTime behind the four m_Rno.
   Left: (1) &normal gets $s6 and &pInfo $s7, the game the other way round (equal weight; the order of declaration changes nothing);
   (2) in `if (pInfo->m_Flag & 2)` the 3 for m_Rno1 gets $v0, the game loads it first, into $a0 (all orders of the four stores and field_0x1710 were tried).
   Next: a return type of a function called there; permute.py from this version. */
static inline int isSaveFlag(u32 flag) { return (CoreSave.m_pSave->m_Flag & flag) != 0; }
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
            field_0x1710 = 0.5f; m_Rno2 = 0; m_Rno3 = 1; m_Rno0 = 1; m_Rno1 = 3;
            if (field_0x564 == OBJ_ID_EM23) {
                field_0x1710 = 0.0f;
                m_Rno2 = 2;
            }
            Snd.SeCall(SE_BLK_2, 0x107, *this, 0, 0, 0, 0);
            return 2;
        }
        cVec pos; int isHole = 0; if (Sys.m_RoomNo == 0x409 && isSaveFlag(0x8000)) { pos.x = -33.0f; pos.y = -17.0f; pos.z = -4.0f; f32 distSq = capVu0MagnitudeSqXZ(pos, *m_pPos); if (distSq > 56.25f && distSq < 144.0f) { isHole = 1; } } if (isHole) {
            decHp(100, 0, 1, 0);
            m_Rot.y = capVu0Atan2(normal.x, normal.z) + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
            SetEffectPos((eEffDataType)0, (eEffId)0x57, 0, *m_pPos, 1.0f, -1);
            Snd.SeCall(SE_BLK_2, 0xD2, *m_pPos, 0, 0);
            Snd.SeCall(SE_BLK_2, 0xD3, *m_pPos, 0, 0);
            m_Rno0 = 1; m_Rno1 = 3; m_Rno2 = 0; m_Rno3 = 2; m_MutekiTime = 15.0f;
            return 1;
        }
        decHp(10, 0, 1, 0);
        if (angAbs < PI / 2.0f) {
            m_Rno0 = 1; m_Rno1 = 4; m_Rno2 = 2; m_Rno3 = 1;
        } else {
            m_Rno0 = 1; m_Rno1 = 4; m_Rno2 = 2; m_Rno3 = 0;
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
            field_0x1710 = 0.5f; m_Rno2 = 0; m_Rno3 = 1; m_Rno0 = 1; m_Rno1 = 3;
            if (field_0x564 == OBJ_ID_EM23) {
                field_0x1710 = 0.0f;
                m_Rno2 = 2;
            }
            Snd.SeCall(SE_BLK_2, 0x107, *this, 0, 0, 0, 0);
            return 2;
        }
        cVec pos; int isHole = 0; if (Sys.m_RoomNo == 0x409 && isSaveFlag(0x8000)) { pos.x = -33.0f; pos.y = -17.0f; pos.z = -4.0f; f32 distSq = capVu0MagnitudeSqXZ(pos, *m_pPos); if (distSq > 56.25f && distSq < 144.0f) { isHole = 1; } } if (isHole) {
            decHp(100, 0, 1, 0);
            m_Rot.y = capVu0Atan2(normal.x, normal.z) + PI;
            m_Rot.y = Adjust_theta(m_Rot.y);
            SetEffectPos((eEffDataType)0, (eEffId)0x57, 0, *m_pPos, 1.0f, -1);
            Snd.SeCall(SE_BLK_2, 0xD2, *m_pPos, 0, 0);
            Snd.SeCall(SE_BLK_2, 0xD3, *m_pPos, 0, 0);
            m_Rno0 = 1; m_Rno1 = 3; m_Rno2 = 0; m_Rno3 = 2; m_MutekiTime = 15.0f;
            return 1;
        }
        decHp(10, 0, 1, 0);
        if (angAbs < PI / 2.0f) {
            m_Rno0 = 1; m_Rno1 = 4; m_Rno2 = 2; m_Rno3 = 1;
        } else {
            m_Rno0 = 1; m_Rno1 = 4; m_Rno2 = 2; m_Rno3 = 0;
        }
        return 1;
    }
    return 0;
}





