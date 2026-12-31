/* 98.21%, 112 of 112 instructions. Proven: `max < ABS(x) ? max : ..` with ABS as a macro gives the comparison twice. Stuck in the last value: the game copies the angle in the slot of `bc1t` and
   then has `neg.s $f13,$f12`, ours `bc1fl; neg.s $f12,$f12` with the copy behind. Excluded: about 600 forms of the absolute value (macro, value, const &, two returns, a local), each with the smaller value as a macro, a ternary, an if and an inline function.
   The copy of limitTurn (`f32 a = ang; a = absAng(a);`) gives the right neg but one mov.s too many. Turn_dest_dir, Dest_ck and Turn_dest_Y have the same block */
static inline f32 absY(const f32 &x) { f32 a = x; if (!(x > 0.0f)) a = -x; return a; }
static inline f32 limitAng(f32 x, f32 m) { return m < ABS(x) ? m : absY(x); }
f32 Turn_dest(const f32 *pos, f32 ang, const f32 *dest, f32 max) {
    f32 x = dest[0] - pos[0];
    f32 z = dest[2] - pos[2];
    if (x == 0.0f && z == 0.0f) {
        return 0.0f;
    }
    f32 diff = getAng(x, z) - ang;
    NORMALIZE_ANG(diff);
    f32 sign = -1.0f;
    if (diff > 0.0f) {
        sign = 1.0f;
    }
    return limitAng(diff, max) * sign;
}
