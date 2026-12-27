/* 97.55%, 814 instructions for 816. Include: capVu0.h, cHeap.h, memory.h.
   1. The end of the loop over j: the game keeps 3 (div / 2) out of both loops and makes 3 + 1 anew in front of the loop over j (li 3; addiu $s7, 1), its test on entry is slti 4.
      Ours: the test on entry and the one at the end share div / 2 + 1, both go out of the outer loop as 4 ($fp), and i + 1 gets $s7 for $fp. Everything behind it (0x82C to 0x964, 12 rows) follows from it.
      Needed: an end whose "+ 1" is not the same expression as that of the entry, while div / 2 is. `j < -div / 2 + 1 + div` gives 98.16% (li -6; sra; addiu 7), only a hint. `-start + 1` with
      `int start = -div / 2;` gives 98.04% (one negu too many). `div` has to be set in front of the outer loop: then 6 lies in .rodata behind the radii (0x44e2ec), as in the game.
      Excluded: end or half as a variable inside or outside of the loop, >>, u32, <=, j from -div / 2 with j + 1, while loops, const int.
   2. m_ParamB[0], [1], [2] at the top are read into $v1, $v0, $v1, ours $v0, $v1, $v0. Excluded: other types of the members, locals, another order. */
int esp03::setup(tagEFF_PARAM *pParam) {
    m_RadiusX = m_pEst->m_ParamF[0];
    m_RadiusY = m_pEst->m_ParamF[1];
    m_RingPointNum = m_pEst->m_ParamB[0] + 1;
    field_0x328 = m_pEst->m_ParamB[1] != 0;
    m_ArmNo = m_pEst->m_ParamB[2];
    m_TubeNum = TUBE_NUM;
    m_BallNum = BALL_NUM;
    m_RingPointNum = TUBE_POINT_NUM;
    m_TriangleNum = SIDE_NUM * 2;
    m_SideNum = SIDE_NUM;
    u32 quadNum = BALL_DIV_NUM * BALL_DIV_NUM;
    m_BallPointNum = quadNum * 4;
    m_BallQuadNum = quadNum;
    m_BallTriangleNum = quadNum * 2;
    m_BallVertexNum = m_BallQuadNum * m_BallNum * 6;
    m_TubeVertexNum = m_SideNum * m_TubeNum * 6;
    u32 size = (m_TubeVertexNum + m_BallVertexNum) * sizeof(ESP_STRIP_PACKET::VERTEX) + 0xF0;
    m_pArmPacket[0] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
    if (!m_pArmPacket[0]) {
        return 0;
    }
    m_pArmPacket[1] = (ESP_STRIP_PACKET *)_MemoryAlloc(size, 16, EspHeap);
    if (!m_pArmPacket[1]) {
        return 0;
    }
    m_pPoint = (cVec *)_MemoryAlloc(m_RingPointNum * m_TubeNum * sizeof(cVec), 16, EspHeap);
    if (!m_pPoint) {
        return 0;
    }
    m_pShape = (cVec *)_MemoryAlloc((m_RingPointNum * 2 + m_BallNum) * sizeof(cVec), 16, EspHeap);
    if (!m_pShape) {
        return 0;
    }
    m_RadiusX = m_RadiusY = 0.1f;
    m_pShape[0].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[1].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[2].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[3].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[4].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[5].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[6].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[7].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[8].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[9].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[10].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[11].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[12].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[13].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[14].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[15].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[16].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[17].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[18].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[19].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[20].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[21].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[22].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[23].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[24].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[25].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[26].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_RadiusX = m_RadiusY = 0.075f;
    m_pShape[27].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[28].set(-m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[29].set(0.0f, m_RadiusY, 0.0f, 1.0f);
    m_pShape[30].set(m_RadiusX / 1.414f, m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[31].set(m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[32].set(m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[33].set(0.0f, -m_RadiusY, 0.0f, 1.0f);
    m_pShape[34].set(-m_RadiusX / 1.414f, -m_RadiusY / 1.414f, 0.0f, 1.0f);
    m_pShape[35].set(-m_RadiusX, 0.0f, 0.0f, 1.0f);
    m_pShape[JOINT_NO].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pShape[JOINT_NO + 1].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pShape[JOINT_NO + 2].set(0.0f, 0.0f, 0.0f, 1.0f);
    m_pBallShape = (cVec *)_MemoryAlloc(m_BallPointNum * (BALL_NUM * sizeof(cVec)), 16, EspHeap);
    if (!m_pBallShape) {
        return 0;
    }
    m_pPoint2 = (cVec *)_MemoryAlloc(m_BallVertexNum * sizeof(cVec), 16, EspHeap);
    if (!m_pPoint2) {
        return 0;
    }
    f32 radius[BALL_NUM] = {0.115f, 0.1f, 0.075f};
    int div = BALL_DIV_NUM;
    int no = 0;
    for (u32 i = 0; i < BALL_NUM; i++) {
        for (int j = -div / 2 + 1; j < div / 2 + 1; j++) {
            f32 y0;
            f32 ang0 = (j - 1) * PI / div;
            y0 = capVu0Sin(Adjust_theta(ang0)) * radius[i];
            f32 ang1 = j * PI / div;
            f32 y1 = capVu0Sin(Adjust_theta(ang1)) * radius[i];
            f32 radius0 = capVu0Cos(Adjust_theta(ang0)) * radius[i];
            f32 radius1 = capVu0Cos(Adjust_theta(ang1)) * radius[i];
            f32 shift = (j & 1) * 0.5f;
            for (int k = 0; k < BALL_DIV_NUM; k++) {
                f32 angle0 = (k + 0.0f + shift) / div * (PI * 2.0f) - PI;
                f32 sin0 = capVu0Sin(Adjust_theta(angle0));
                f32 cos0 = capVu0Cos(Adjust_theta(angle0));
                f32 angle1 = (k + 0.5f + shift) / div * (PI * 2.0f) - PI;
                f32 sin1 = capVu0Sin(Adjust_theta(angle1));
                f32 cos1 = capVu0Cos(Adjust_theta(angle1));
                f32 angle2 = (k + 1.0f + shift) / div * (PI * 2.0f) - PI;
                f32 sin2 = capVu0Sin(Adjust_theta(angle2));
                f32 cos2 = capVu0Cos(Adjust_theta(angle2));
                f32 angle3 = (k + 1.5f + shift) / div * (PI * 2.0f) - PI;
                f32 sin3 = capVu0Sin(Adjust_theta(angle3));
                f32 cos3 = capVu0Cos(Adjust_theta(angle3));
                m_pBallShape[no++] = cVec(sin0 * radius1, y1, cos0 * radius1);
                m_pBallShape[no++] = cVec(sin1 * radius0, y0, cos1 * radius0);
                m_pBallShape[no++] = cVec(sin2 * radius1, y1, cos2 * radius1);
                m_pBallShape[no++] = cVec(sin3 * radius0, y0, cos3 * radius0);
            }
        }
    }
    return 1;
}
