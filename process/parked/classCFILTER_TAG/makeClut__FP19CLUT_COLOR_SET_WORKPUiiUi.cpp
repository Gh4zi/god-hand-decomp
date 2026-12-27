/* main:0x2a2ed0. 42%, 478 of 454 instructions, first version. Two blocks more (b, bltz): a conversion of an unsigned number that the game does once.
   Next: the conversions of from and j one by one against the game's (from & 0xFF is tested once, in front of the loop); the registers follow. */
void makeClut(CLUT_COLOR_SET_WORK *pSet, u32 *pClut, int mode, u32 color) {
    u16 colorNum = pSet->m_ColorNum;
    u16 alphaNum = pSet->m_AlphaNum;
    CLUT_COLOR_SET_WORK set = *pSet;
    f32 power = 1.0f;

    if (mode == 1) {
        power = 31.0f / (2.0f * CamWork()->m_Fov) * 2.0f;
    }
    for (int i = 255; i >= 0; i--) {
        pClut[i] = 0x80FFFFFF;
    }
    if (colorNum) {
        int i = 0;
        int rest = colorNum - 1;
        sortPoint((s16 *)set.m_ColorPos, &set.m_Color[0].rgba, 0, rest);
        do {
            u32 num = (u32)(powf(set.m_ColorPos[i + 1] / 255.0f, power) * 255.0f) - (u32)(powf(set.m_ColorPos[i] / 255.0f, power) * 255.0f) + 1;
            u32 pos = (u32)(powf(set.m_ColorPos[i] / 255.0f, power) * 255.0f);
            u32 from = set.m_Color[i].rgba;
            u32 to = set.m_Color[i + 1].rgba;
            if (mode) {
                num -= num >> 3;
            }
            f32 stepR = (f32)(int)((to & 0xFF) - (from & 0xFF)) / (f32)num;
            f32 stepG = (f32)(int)(((to & 0xFF00) >> 8) - ((from & 0xFF00) >> 8)) / (f32)num;
            f32 stepB = (f32)(int)(((to & 0xFF0000) >> 16) - ((from & 0xFF0000) >> 16)) / (f32)num;
            u32 j = 0;
            do {
                if (mode && !(pos & 7)) {
                    pClut[pos] = color;
                    pos++;
                }
                int r = (int)((f32)(from & 0xFF) + stepR * (f32)j);
                int g = (int)((f32)((from & 0xFF00) >> 8) + stepG * (f32)j);
                int b = (int)((f32)((from & 0xFF0000) >> 16) + stepB * (f32)j);
                pClut[pos] = (r & 0xFF) | (g << 8 & 0xFF00) | (b << 16 & 0xFF0000) | 0x80000000;
                j++;
                pos++;
                num--;
            } while (num);
            i++;
            rest--;
        } while (rest);
    }
    if (alphaNum) {
        int i = 0;
        int rest = alphaNum - 1;
        sortPoint((s16 *)set.m_AlphaPos, &set.m_Alpha[0].rgba, 0, rest);
        do {
            u32 pos = set.m_AlphaPos[i];
            u32 num = set.m_AlphaPos[i + 1] - pos + 1;
            u32 from = set.m_Alpha[i].rgba;
            u32 to = set.m_Alpha[i + 1].rgba;
            if (mode) {
                num -= num >> 3;
            }
            f32 step = (f32)(int)(((to & 0xFF000000) >> 24) - ((from & 0xFF000000) >> 24)) / (f32)num;
            u32 j = 0;
            do {
                if (mode && !(pos & 7)) {
                    pClut[pos] = color;
                    pos++;
                }
                int a = (int)((f32)((from & 0xFF000000) >> 24) + step * (f32)j);
                pClut[pos] = (pClut[pos] & 0xFFFFFF) | a << 24;
                j++;
                pos++;
                num--;
            } while (num);
            i++;
            rest--;
        } while (rest);
    }
}
