/* main:0x2a35e8. 50%, 190 of 190 instructions; only the loop of FIL_CLUT_DEPTH is open, the same as in drawDepthBlur: FilClutDepth[i - 1] is loaded three times (srl 25; lbu +3; lw), and what follows the
   first load begins a new block (the address is calculated again); near, far and pCamWork are loaded in the loop although nothing in it stores to them; the srl 25 has no
   use left. So a test of alpha stood there whose body was a call or a store and which the compiler dropped after flow. A printf behind (alpha > 0x80) is not
   dropped, and the .rodata of the file has no string for it. Next: int alpha and a test for below zero; a body without a string. */
/* calcDepthDist: see drawDepthBlur */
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
            u32 color = FilClutDepth[i - 1];
            u32 alpha = (color >> 24) / 2;
            f32 dist = calcDepthDist(pCam, 0xE0 - (color >> 24));
            f32 nearDist = cFilter_tag.m_Work.field_0x008;
            f32 farDist = cFilter_tag.m_Work.field_0x00c;
            if (nearDist < dist) {
                alpha = (u32)((dist - nearDist) * (128.0f / (farDist - nearDist)));
                if (alpha > 0x80) {
                    alpha = 0x80;
                }
            } else {
                alpha = 0;
            }
            FilClut[i - 1] = (color & 0xFFFFFF) | alpha << 24;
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
