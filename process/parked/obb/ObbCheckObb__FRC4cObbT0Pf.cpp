/* 82.4%, 759 of 761 instructions; everything behind the first two loops is right. Stuck: the address of the row rot[i] is made in the inner loop, the game
   makes it in front of it ($s5); so the frame has one quadword too few and other addresses lie on the stack.
   Excluded: the size without the sign as macro, by value, by reference, through a local; the rows of the boxes as cVec.
   Next: another way to read rot[i][j] for the second matrix, so that its address counts more. */
int ObbCheckObb(const cObb &a, const cObb &b, f32 *pDist) {
    f32 rot[4][4];
    f32 size[4][4];
    cVec axis[3];
    f32 small = 0.001f;
    *pDist = 0.0f;
    for (u16 i = 0; i < 3; i++) {
        for (u16 j = 0; j < 3; j++) {
            axis[0].set(a.m_Rot.m[i][0], a.m_Rot.m[i][1], a.m_Rot.m[i][2]);
            axis[1].set(b.m_Rot.m[j][0], b.m_Rot.m[j][1], b.m_Rot.m[j][2]);
            rot[i][j] = sceVu0InnerProduct(axis[0].normalize(), axis[1].normalize());
            size[i][j] = absF(rot[i][j]) + small;
        }
    }
    cVec dir = b.m_Center - a.m_Center;
    axis[0].set(a.m_Rot.m[0][0], a.m_Rot.m[0][1], a.m_Rot.m[0][2]);
    axis[1].set(a.m_Rot.m[1][0], a.m_Rot.m[1][1], a.m_Rot.m[1][2]);
    axis[2].set(a.m_Rot.m[2][0], a.m_Rot.m[2][1], a.m_Rot.m[2][2]);
    dir = cVec(sceVu0InnerProduct(dir, axis[0].normalize()), sceVu0InnerProduct(dir, axis[1].normalize()), sceVu0InnerProduct(dir, axis[2].normalize()));
    f32 sizeA;
    f32 sizeB;
    for (u16 i = 0; i < 3; i++) {
        sizeA = a.m_Half.v[i];
        sizeB = b.m_Half.x * size[i][0] + b.m_Half.y * size[i][1] + b.m_Half.z * size[i][2];
        if (sizeA + sizeB < absF(dir.v[i])) {
            return 0;
        }
        if (*pDist < sizeA + sizeB) {
            *pDist = sizeA + sizeB;
        }
    }
    for (u16 i = 0; i < 3; i++) {
        sizeA = a.m_Half.x * size[0][i] + a.m_Half.y * size[1][i] + a.m_Half.z * size[2][i];
        sizeB = b.m_Half.v[i];
        if (isApart(sizeA, sizeB, dir.x * rot[0][i] + dir.y * rot[1][i] + dir.z * rot[2][i])) {
            return 0;
        }
        if (*pDist < sizeA + sizeB) {
            *pDist = sizeA + sizeB;
        }
    }
    sizeA = a.m_Half.y * size[2][0] + a.m_Half.z * size[1][0];
    sizeB = b.m_Half.y * size[0][2] + b.m_Half.z * size[0][1];
    if (isApart(sizeA, sizeB, dir.z * rot[1][0] - dir.y * rot[2][0])) {
        return 0;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    sizeA = a.m_Half.y * size[2][1] + a.m_Half.z * size[1][1];
    sizeB = b.m_Half.x * size[0][2] + b.m_Half.z * size[0][0];
    if (isApart(sizeA, sizeB, dir.z * rot[1][1] - dir.y * rot[2][1])) {
        return 0;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    sizeA = a.m_Half.y * size[2][2] + a.m_Half.z * size[1][2];
    sizeB = b.m_Half.x * size[0][1] + b.m_Half.y * size[0][0];
    if (isApart(sizeA, sizeB, dir.z * rot[1][2] - dir.y * rot[2][2])) {
        return 0;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    sizeA = a.m_Half.x * size[2][0] + a.m_Half.z * size[0][0];
    sizeB = b.m_Half.y * size[1][2] + b.m_Half.z * size[1][1];
    if (isApart(sizeA, sizeB, dir.x * rot[2][0] - dir.z * rot[0][0])) {
        return 0;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    sizeA = a.m_Half.x * size[2][1] + a.m_Half.z * size[0][1];
    sizeB = b.m_Half.x * size[1][2] + b.m_Half.z * size[1][0];
    if (isApart(sizeA, sizeB, dir.x * rot[2][1] - dir.z * rot[0][1])) {
        return 0;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    sizeA = a.m_Half.x * size[2][2] + a.m_Half.z * size[0][2];
    sizeB = b.m_Half.x * size[1][1] + b.m_Half.y * size[1][0];
    if (isApart(sizeA, sizeB, dir.x * rot[2][2] - dir.z * rot[0][2])) {
        return 0;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    sizeA = a.m_Half.x * size[1][0] + a.m_Half.y * size[0][0];
    sizeB = b.m_Half.y * size[2][2] + b.m_Half.z * size[2][1];
    if (isApart(sizeA, sizeB, dir.y * rot[0][0] - dir.x * rot[1][0])) {
        return 0;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    sizeA = a.m_Half.x * size[1][1] + a.m_Half.y * size[0][1];
    sizeB = b.m_Half.x * size[2][2] + b.m_Half.z * size[2][0];
    if (isApart(sizeA, sizeB, dir.y * rot[0][1] - dir.x * rot[1][1])) {
        return 0;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    sizeA = a.m_Half.x * size[1][2] + a.m_Half.y * size[0][2];
    sizeB = b.m_Half.x * size[2][1] + b.m_Half.y * size[2][0];
    if (isApart(sizeA, sizeB, dir.y * rot[0][2] - dir.x * rot[1][2])) {
        return 0;
    }
    if (*pDist < sizeA + sizeB) {
        *pDist = sizeA + sizeB;
    }
    return 1;
}
