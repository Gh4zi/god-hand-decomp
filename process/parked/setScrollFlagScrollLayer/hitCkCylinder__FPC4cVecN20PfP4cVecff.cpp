/* 92.94%, only stack places: the vector (0, 0, z) has to lie at 0xA0, where the copy of *pos of the first product was, and the result at 0xB0; here the other way round.
   Same 1.0 through the pointer in $s3: perhaps one variable for both. Next: func_002DACE8 / hitCkBox is the same function with a box, not written yet. */
bool hitCkCylinder(const cVec *from, const cVec *to, const cVec *pos, f32 *pDist, cVec *pHit, f32 radius, f32 posRadius) {
    cVec v = *to - *from;
    f32 xz = fpuSqrt(v.x * v.x + v.z * v.z);
    f32 length = fpuSqrt(v.x * v.x + v.y * v.y + v.z * v.z);
    cMatrix mtx;
    mtx.setUnit();
    sceVu0RotMatrixX(mtx, mtx, -capVu0Atan2(v.y, xz));
    sceVu0RotMatrixY(mtx, mtx, capVu0Atan2(v.x, v.z));
    sceVu0CopyVector(mtx.row(3), *from);
    cMatrix inv;
    sceVu0InversMatrix(inv, mtx);
    cVec p = inv * *pos;
    if (p.z > 0.0f && p.z < length) {
        f32 dist = fpuSqrt(p.x * p.x + p.y * p.y);
        if (dist < radius + posRadius) {
            if (pDist) {
                *pDist = dist;
            }
            if (pHit) {
                *pHit = mtx * cVec(0.0f, 0.0f, p.z);
            }
            if (bitCkTop(Sys.m_Flag58c, 26)) {
                drawCircleLine(from, to, radius + 1.0f, 0xFFFF0000);
            }
            return true;
        }
    }
    if (bitCkTop(Sys.m_Flag58c, 26)) {
        drawCircleLine(from, to, radius, 0xFFFFFFFF);
    }
    return false;
}
