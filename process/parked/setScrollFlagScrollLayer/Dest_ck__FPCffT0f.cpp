/* 97.06% (one mov.s too many); with `if (x > 0.0f) return x; return -x;` in place of absX 98.02%, 101 of 101 instructions: then `bc1tl` for `bc1t` and `neg.s $f1,$f1` for `$f1,$f12`. The cause is the one of Turn_dest */
static inline f32 absX(f32 x) { f32 a = x; a = absAng(a); return a; }
static inline f32 limitAng(f32 x, f32 m) { return m < ABS(x) ? m : absX(x); }
int Dest_ck(const f32 *pos, f32 ang, const f32 *dest, f32 max) {
    f32 x = dest[0] - pos[0];
    f32 z = dest[2] - pos[2];
    f32 diff = getAng(x, z) - ang;
    NORMALIZE_ANG(diff);
    return limitAng(diff, max) == max ? 0 : 1;
}
