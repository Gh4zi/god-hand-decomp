/* 87.7%, equal length, with TEXEL_UV(u, v) as SCE_GS_SET_UV(calcTexel(u), calcTexel(v)), an inline int of x * 16 + 8 (84.8% with the macro of the file, which copyScreen needs). In the first loop u0 and u1 have each other's register (the game: u0 $a3, u1 $t0), and the VIF code is in $a0 (ours $v0), so the tag and the
 * registers behind it move by one. Excluded: other order of the declarations and assignments of u0, u1; u16 for them (worse); p moved on behind the tag.
 * Proved: `scale` in front of Gp_alloc ($f20), pTop behind the test, one `i` for both loops (the second one counts up), x1 before the `if`.
 * Next: tools/permute.py on this text; PUT_QUAD writes the second half of the uv or the VIF code in another statement. */
void esp06::blur(int no, u32 dst, u32 src, int isX, int isY) {
    int i;
    f32 scale = 256.0f;
    u64 *p = (u64 *)Gp_alloc(0x1050);
    if (p == 0) {
        return;
    }
    u64 *pTop = p;
    GLOW_QUAD *pQuad;
    GLOW_END *pEnd;
    PUT_START(p, 4);
    PUT_REG(p, SCE_GS_SET_FRAME(dst >> 5, GLOW_W / 64, SCE_GS_PSMCT32, 0), SCE_GS_FRAME_1);
    PUT_REG(p, SCE_GS_SET_ZBUF(GLOW_ZBUF, SCE_GS_PSMZ16S, 1), SCE_GS_ZBUF_1);
    PUT_REG(p, SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 1), SCE_GS_TEST_1);
    PUT_REG(p, SCE_GS_SET_ALPHA(0, 2, 2, 1, 0x80), SCE_GS_ALPHA_1);
    if (isX) {
        for (i = 0; i < 25; i++) {
            int x0 = s_Offset[i];
            int x1 = x0 + (GLOW_W - 1);
            int u0;
            int u1;
            if (x0 < 0) {
                u0 = -x0;
                u1 = GLOW_W - 1;
                x0 = 0;
            } else {
                u0 = 0;
                u1 = GLOW_W - 1 - x0;
                x1 = GLOW_W - 1;
            }
            PUT_QUAD(p, pQuad, pEnd, GLOW_PRIM, SCE_GS_SET_TEX0(src, GLOW_W / 64, SCE_GS_PSMCT32, 7, 7, 1, 0, 0, 0, 0, 0, 1), x0, 0, x1, GLOW_H, u0, 0, u1, GLOW_H,
                    (int)(s_Weight[i] * scale), (int)(s_Weight[i] * scale), (int)(s_Weight[i] * scale));
        }
    } else if (isY) {
        for (i = 0; i < 25; i++) {
            int y0 = s_Offset[i];
            int y1 = y0 + GLOW_H;
            int v0;
            int v1;
            if (y0 < 0) {
                v0 = -y0;
                v1 = GLOW_H;
                y0 = 0;
            } else {
                v0 = 0;
                v1 = GLOW_H - y0;
                y1 = GLOW_H;
            }
            PUT_QUAD(p, pQuad, pEnd, GLOW_PRIM, SCE_GS_SET_TEX0(src, GLOW_W / 64, SCE_GS_PSMCT32, 7, 7, 1, 0, 0, 0, 0, 0, 1), 0, y0, GLOW_W - 1, y1, 0, v0, GLOW_W - 1, v1,
                    (int)(s_Weight[i] * scale), (int)(s_Weight[i] * scale), (int)(s_Weight[i] * scale));
        }
    }
    PUT_RESTORE(p);
    *(u16 *)pTop = (((int)p - (int)pTop) >> 4) - 1;
    OtManager.add(OT_TYPE_4, no, pTop, 0);
}
