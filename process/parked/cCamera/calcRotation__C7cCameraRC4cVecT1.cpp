/* 94.12%, the same number of instructions: in the first call of capVu0Atan2 the game loads dir.z in front of dir.x (ours x, z; the second call is right). Excluded: a reference to z, inline functions, the test turned round */
cVec cCamera::calcRotation(const cVec &from, const cVec &to) const {
    cVec dir = from - to;
    cVec rot;
    if (dir.x == 0.0f && dir.z == 0.0f) {
        rot.y = 0.0f;
    } else {
        rot.y = capVu0Atan2(dir.x, dir.z);
    }
    cMatrix mtx;
    MtxInitRotY(mtx, -rot.y);
    dir *= mtx;
    if (dir.y == 0.0f && dir.z == 0.0f) {
        rot.x = 0.0f;
    } else {
        rot.x = -capVu0Atan2(dir.y, dir.z);
    }
    rot.z = 0.0f;
    return rot;
}
