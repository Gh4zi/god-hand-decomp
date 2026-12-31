/* main: MATCH with the option, in place of the form in src/ (which matches only without it). Needs the option -mvu0-use-vf0-vf15 (process/leads/vu0_option.md); without it the old form stays. */
void Fil_clut_set(u32 type) {
    switch (type) {
    case FIL_CLUT_0:
        makeClut(&cFilter_tag.m_Work.field_0x014, FilClut, 0, 0x80808080);
        break;
    case FIL_CLUT_1:
        makeClut(&cFilter_tag.m_Work.field_0x078[1], FilClut, 0, 0x80808080);
        break;
    case FIL_CLUT_2:
        makeClut(&cFilter_tag.m_Work.field_0x078[2], FilClut, 1, 0x80808080);
        break;
    case FIL_CLUT_4:
        makeClut(&cFilter_tag.m_Work.field_0x078[0], FilClut, 1, 0);
        break;
    case FIL_CLUT_5:
        makeClut(&cFilter_tag.m_Work.field_0x078[3], FilClut, 0, 0x80808080);
        break;
    case FIL_CLUT_6:
        makeClut(&cFilter_tag.m_Work.field_0x208, FilClut, 0, 0x80808080);
        break;
    case FIL_CLUT_DEPTH: {
        cCamera *pCam = CamWork();
        for (int i = 256; i; i--) {
            u32 alpha = (FilClutDepth[i - 1] >> 24) / 2;
            f32 rate;
            /* FAKE: the game calculates a number from alpha here and does not use it; the formula is not known */
            rate = 1.0f - alpha / 255.0f;
            alpha = (u32)((1.0f - rate * rate * rate) * 255.0f);
            alpha = 0;
            f32 dist = calcDepthDist(pCam, (0xE0 - (FilClutDepth[i - 1] >> 24)) << 5);
            f32 nearDist = cFilter_tag.m_Work.field_0x008;
            f32 farDist = cFilter_tag.m_Work.field_0x00c;
            if (nearDist < dist) {
                rate = (dist - nearDist) * (128.0f / (farDist - nearDist));
                alpha = (u32)rate;
                if (alpha > 0x80) {
                    alpha = 0x80;
                }
            }
            FilClut[i - 1] = (FilClutDepth[i - 1] & 0xFFFFFF) | alpha << 24;
        }
        break;
    }
    }
    FlushCache(0);
    int num = 256;
    for (int i = 0; num; i++, num--) {
        FilClutCsm[i] = FilClut[ClutCsmTbl[i]];
    }
    FlushCache(0);
}
