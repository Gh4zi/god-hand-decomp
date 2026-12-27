/* 81.13%, 761 instructions for 763, 101 blocks for 101. Include: cHeap.h, cObj.h, fpu.h, mtx.h, string.h or what declares memcpy.
   Open: the game copies the pointer that getParts() returns (daddu $v1, $v0) before it reads 0xB0, 0xB4, 0xB8 from it, at all ten places; the copy is missing here (a pointer to the matrix is only close to it).
   With `m_pObj->getParts(7)->getWorldTranslation()` 54.91% (98 blocks), with `cParts *p; p = getParts(7); .. = p->getWorldTranslation()` 77.72%: so there is a variable or a parameter of an inline function between them.
   Excluded: an inline function getPartsPos(obj, no) with the pointer as a variable of its own (57.80%), one more inline function around getParts() (57.40%), a pointer to the row of the matrix (73.46%).
   The second memcpy has m_RingPointNum in $a2 and
   m_RingPointNum * 16 made after it. */
void esp03::update() {
    espBase::update();
    if (!m_pObj) {
        return;
    }
    cVec start;
    cVec end;
    cMatrix rot;
    cVec offset;
    u32 i;
    switch (m_ArmNo) {
    case 0:
    default:
        cMatrix *p7;
        p7 = &m_pObj->getParts(7)->m_Mtx;
        start = cVec(p7->m[3][0], p7->m[3][1], p7->m[3][2]);
        cMatrix *p8;
        p8 = &m_pObj->getParts(8)->m_Mtx;
        end = cVec(p8->m[3][0], p8->m[3][1], p8->m[3][2]);
        break;
    case 1:
        cMatrix *p13;
        p13 = &m_pObj->getParts(13)->m_Mtx;
        start = cVec(p13->m[3][0], p13->m[3][1], p13->m[3][2]);
        cMatrix *p14;
        p14 = &m_pObj->getParts(14)->m_Mtx;
        end = cVec(p14->m[3][0], p14->m[3][1], p14->m[3][2]);
        break;
    }
    cVec dir = end - start;
    f32 lengthXZ = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
    f32 length = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
    memcpy(m_pPoint, m_pShape, m_RingPointNum * 128 >> 3);
    for (i = m_RingPointNum / 2; i < m_RingPointNum; i++) {
        m_pPoint[i].z = length;
    }
    rot.setUnit();
    sceVu0RotMatrixX(rot, rot, -capVu0Atan2(dir.y, lengthXZ));
    sceVu0RotMatrixY(rot, rot, capVu0Atan2(dir.x, dir.z));
    sceVu0CopyVector(rot[3], start);
    for (i = 0; i < m_RingPointNum; i++) {
        m_pPoint[i] *= rot;
    }
    if (m_TubeNum > 1) {
        switch (m_ArmNo) {
        case 0:
        default:
            cMatrix *p8;
            p8 = &m_pObj->getParts(8)->m_Mtx;
            start = cVec(p8->m[3][0], p8->m[3][1], p8->m[3][2]);
            offset.set(-0.05f, 0.0f, 0.0f);
            sceVu0ApplyMatrix(offset, m_pObj->getParts(10)->m_Mtx, offset);
            end = offset;
            break;
        case 1:
            cMatrix *p14;
            p14 = &m_pObj->getParts(14)->m_Mtx;
            start = cVec(p14->m[3][0], p14->m[3][1], p14->m[3][2]);
            offset.set(0.05f, 0.0f, 0.0f);
            sceVu0ApplyMatrix(offset, m_pObj->getParts(16)->m_Mtx, offset);
            end = offset;
            break;
        }
        dir = end - start;
        lengthXZ = fpuSqrt(dir.x * dir.x + dir.z * dir.z);
        length = fpuSqrt(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z);
        memcpy(m_pPoint + m_RingPointNum, m_pShape + m_RingPointNum, m_RingPointNum * 128 >> 3);
        for (i = m_RingPointNum / 2; i < m_RingPointNum; i++) {
            m_pPoint[i + m_RingPointNum].z = length;
        }
        rot.setUnit();
        sceVu0RotMatrixX(rot, rot, -capVu0Atan2(dir.y, lengthXZ));
        sceVu0RotMatrixY(rot, rot, capVu0Atan2(dir.x, dir.z));
        sceVu0CopyVector(rot[3], start);
        for (i = 0; i < m_RingPointNum; i++) {
            m_pPoint[i + m_RingPointNum] *= rot;
        }
    }
    switch (m_ArmNo) {
    case 0:
    default:
        cMatrix *p7;
        p7 = &m_pObj->getParts(7)->m_Mtx;
        m_pShape[JOINT_NO] = cVec(p7->m[3][0], p7->m[3][1], p7->m[3][2]);
        cMatrix *p8;
        p8 = &m_pObj->getParts(8)->m_Mtx;
        m_pShape[JOINT_NO + 1] = cVec(p8->m[3][0], p8->m[3][1], p8->m[3][2]);
        offset.set(-0.05f, 0.0f, 0.0f);
        sceVu0ApplyMatrix(offset, m_pObj->getParts(10)->m_Mtx, offset);
        m_pShape[JOINT_NO + 2] = offset;
        break;
    case 1:
        cMatrix *p13;
        p13 = &m_pObj->getParts(13)->m_Mtx;
        m_pShape[JOINT_NO] = cVec(p13->m[3][0], p13->m[3][1], p13->m[3][2]);
        cMatrix *p14;
        p14 = &m_pObj->getParts(14)->m_Mtx;
        m_pShape[JOINT_NO + 1] = cVec(p14->m[3][0], p14->m[3][1], p14->m[3][2]);
        offset.set(0.05f, 0.0f, 0.0f);
        sceVu0ApplyMatrix(offset, m_pObj->getParts(16)->m_Mtx, offset);
        m_pShape[JOINT_NO + 2] = offset;
        break;
    }
    int ballNo[BALL_NUM] = {0, 1, 2}; /* the ball of each joint */
    for (i = 0; i < m_BallNum; i++) {
        u32 no = i * 6 * m_BallQuadNum;
        u32 shapeNo = ballNo[i] * 4 * m_BallQuadNum;
        for (u32 j = 0; j < m_BallQuadNum; j++) {
            m_pPoint2[no] = m_pBallShape[shapeNo] + m_pShape[JOINT_NO + i];
            m_pPoint2[no + 1] = m_pBallShape[shapeNo + 1] + m_pShape[JOINT_NO + i];
            m_pPoint2[no + 2] = m_pBallShape[shapeNo + 2] + m_pShape[JOINT_NO + i];
            m_pPoint2[no + 3] = m_pBallShape[shapeNo + 1] + m_pShape[JOINT_NO + i];
            m_pPoint2[no + 4] = m_pBallShape[shapeNo + 2] + m_pShape[JOINT_NO + i];
            m_pPoint2[no + 5] = m_pBallShape[shapeNo + 3] + m_pShape[JOINT_NO + i];
            shapeNo += 4;
            no += 6;
        }
    }
}
