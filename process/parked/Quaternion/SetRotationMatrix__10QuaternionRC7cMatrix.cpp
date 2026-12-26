/* 98%, 149 of 149. addu a0, this, i * 4 has its operands exchanged at three places. Excluded: *(&x + i), a cast of this, a local pointer, operator f32 *. */
void Quaternion::SetRotationMatrix(const cMatrix &mtx) {
    static const int Next[3] = {1, 2, 0};
    f32 trace = mtx.m[0][0] + mtx.m[1][1] + mtx.m[2][2];
    if (trace > 0.0f) {
        f32 s = sqrtf(trace + 1.0f);
        w = s * 0.5f;
        s = 0.5f / s;
        x = (mtx.m[1][2] - mtx.m[2][1]) * s;
        y = (mtx.m[2][0] - mtx.m[0][2]) * s;
        z = (mtx.m[0][1] - mtx.m[1][0]) * s;
    } else {
        int i = 0;
        if (mtx.m[0][0] < mtx.m[1][1]) {
            i = 1;
        }
        if (mtx.m[i][i] < mtx.m[2][2]) {
            i = 2;
        }
        int j = Next[i];
        int k = Next[j];
        f32 s = sqrtf(mtx.m[i][i] - mtx.m[j][j] - mtx.m[k][k] + 1.0f);
        (*this)[i] = s * 0.5f;
        s = 0.5f / s;
        w = (mtx.m[j][k] - mtx.m[k][j]) * s;
        (*this)[j] = (mtx.m[i][j] + mtx.m[j][i]) * s;
        (*this)[k] = (mtx.m[i][k] + mtx.m[k][i]) * s;
    }
}
