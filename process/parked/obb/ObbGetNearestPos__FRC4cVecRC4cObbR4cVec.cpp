/* 79.57%, 93 of 93 instructions, only registers: `nearest` gets $s4, needs $s0, above the four pointers of the loop.
   It has 7 uses over 51 instructions, the pointers 7 over 31 to 37: with one use more (8) it is the first one. Excluded: row(i), a pointer to the row, axis * dist in a local. */
void ObbGetNearestPos(const cVec &pos, const cObb &box, cVec &nearest) {
    cVec dir = pos - box.m_Center;
    nearest = box.m_Center;
    for (int i = 0; i < 3; i++) {
        cVec axis(box.m_Rot.m[i][0], box.m_Rot.m[i][1], box.m_Rot.m[i][2]);
        f32 dist = sceVu0InnerProduct(dir, axis);
        if (dist > box.m_Half.v[i]) {
            dist = box.m_Half.v[i];
        }
        if (dist < -box.m_Half.v[i]) {
            dist = -box.m_Half.v[i];
        }
        nearest += axis * dist;
    }
}
