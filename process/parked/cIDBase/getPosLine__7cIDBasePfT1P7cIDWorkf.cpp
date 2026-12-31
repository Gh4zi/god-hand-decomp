/* 97.5%. Only i * 8 ($v1, ours $a0) and m_pPos ($a0, ours $v1) are exchanged.
   Excluded: pointer + number, an extra pointer, a second pointer, the lengths as locals. Also excluded: the element written out, an inline function for it. Next: the same cause as getPosCurve. */
int cIDBase::getPosLine(f32 *pX, f32 *pY, cIDWork *pWork, f32 rate) {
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
    cIDPoint *pFrom = &pWork->m_pPos[i];
    *pX = pFrom[0].x + (pFrom[1].x - pFrom[0].x) * t;
    *pY = pFrom[0].y + (pFrom[1].y - pFrom[0].y) * t;
    return 1;
}
