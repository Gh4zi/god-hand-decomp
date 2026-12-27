/* 96.08%. Stuck: `mov.s $f1, range` stands one branch too early (bc1f in place of bc1fl). limitAng is limitTurn without the sign:
   static inline f32 limitAng(f32 ang, f32 max) { if (!(max < ABS(ang))) { f32 a = ang; a = absAng(a); max = a; } return max; } */
int Dest_ck(const f32 *pos, f32 ang, const f32 *dest, f32 range) {
    f32 x = dest[0] - pos[0];
    f32 z = dest[2] - pos[2];
    f32 diff = getAng(x, z) - ang;
    NORMALIZE_ANG(diff);
    return limitAng(diff, range) == range ? 0 : 1;
}
