/* 87%. i has $s0 in the original (shared with the address of the point), ours $a2; the rest follows from it.
   Next: i itself becomes the place of the point. */
int cIDBase::getPosCurve(f32 *pX, f32 *pY, cIDWork *pWork, f32 rate) {
    f32 length[cIDParam::POS_KEY_NUM * 2];

    if (rate > 1.0f) {
        return 0;
    }
    int num = pWork->m_pParam->m_PosNum;
    int i;
    f32 to = 0.0f;
    for (i = 1; i < num - 2; i++) {
        to = rate * pWork->m_PosLength;
        length[i] = getDistance(pWork->m_pPos[i], pWork->m_pPos[i + 1]) + length[i - 1];
        if (length[i] > to) {
            break;
        }
    }
    if (num < 4) {
        return 0;
    }
    f32 t = (to - length[i - 1]) / (length[i] - length[i - 1]);
    cIDPoint *p1 = &pWork->m_pPos[i];
    cIDPoint *p0 = p1 - 1;
    cIDPoint *p2 = p1 + 1;
    cIDPoint *p3 = p1 + 2;
    *pX = ESLib::ESCatMullRom(t, p0->x, p1->x, p2->x, p3->x);
    *pY = ESLib::ESCatMullRom(t, p0->y, p1->y, p2->y, p3->y);
    return 1;
}
