/* 75.16%, 157 instructions for 157, the same operations. permute.py brings it to 96.8% with: `-m_PivotX * m_WidthRate` and `-m_PivotY` written out at each place, the test of bottom moved, `16.0f * place[i][0]`, `right = right + ..`.
   What was found: the loop counts down (3 to 0); x and y are computed first and then stored; [2] and [3] of the corner are the last statements of the loop (the loads of DISPLAY_.. stand before their
   stores); the zeros and ones of place are chains. 0xFFF00 leaves the loop only if the loop is short enough (tools/loops.py): with x read back from pCorner it stays in. */
/* Needs in espWork.cpp: cCamera.h, display.h, fpu.h, gp.h, mtx.h, texture.h, the texts below. */
int espBase::calcCornerFlat(sceVu0IVECTOR *pCorner) {
    sceVu0FVECTOR place[4];
    f32 x0 = -m_PivotX * m_WidthRate;
    f32 x1 = (1.0f - m_PivotX) * m_WidthRate;
    f32 y0 = -m_PivotY;
    f32 y1 = 1.0f - m_PivotY;
    place[0][0] = x0;
    place[0][1] = y0;
    place[1][0] = x1;
    place[1][1] = y0;
    place[2][0] = x0;
    place[2][1] = y1;
    place[3][0] = x1;
    place[3][1] = y1;
    place[0][2] = place[1][2] = place[2][2] = place[3][2] = 0.0f;
    place[0][3] = place[1][3] = place[2][3] = place[3][3] = 1.0f;
    cMatrix mtx;
    MtxCopy(mtx, getLocalMatrix());
    int left = 0;
    int right = 0;
    int top = 0;
    int bottom = 0;
    for (int i = 3; i >= 0; i--) {
        sceVu0ApplyMatrix(place[i], mtx, place[i]);
        int x = (int)(place[i][0] * 16.0f) + ((0x800 - DISPLAY_W / 2) << 4);
        pCorner[i][0] = x;
        int y = (int)(place[i][1] * 16.0f) + (DISPLAY_TOP << 4);
        pCorner[i][1] = y;
        if (x < 0xA0 || x > 0xFF60) {
            return -1;
        }
        if (y < 0xA0 || y > 0xFF60) {
            return -1;
        }
        left += x < (0x800 - DISPLAY_W / 2) << 4;
        right += x > (0x800 - DISPLAY_W / 2 + DISPLAY_W) << 4;
        top += y < DISPLAY_TOP << 4;
        bottom += y > (DISPLAY_TOP + DISPLAY_H) << 4;
        pCorner[i][2] = 0xFFF00;
        pCorner[i][3] = 1;
    }
    if (left == 4 || right == 4 || top == 4 || bottom == 4) {
        return -1;
    }
    g_EspCornerQ[0] = 1.0f;
    g_EspCornerQ[1] = 1.0f;
    g_EspCornerQ[2] = 1.0f;
    g_EspCornerQ[3] = 1.0f;
    return 1;
}
