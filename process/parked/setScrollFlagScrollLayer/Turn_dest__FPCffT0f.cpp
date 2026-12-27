/* 87.7% in this form; 96.5% (3 instructions more) when the smaller value goes into a variable of its own: if (max < ABS(diff)) turn = max; else { a = diff; a = absAng(a); turn = a; }.
   Stuck: the comparison with max is made twice. limitTurn() matches in Turn_dest_dir. Next: the parameter max against a copy of it. */
f32 Turn_dest(const f32 *pos, f32 ang, const f32 *dest, f32 max) {
    f32 x = dest[0] - pos[0];
    f32 z = dest[2] - pos[2];
    if (x == 0.0f && z == 0.0f) {
        return 0.0f;
    }
    f32 diff = getAng(x, z) - ang;
    NORMALIZE_ANG(diff);
    return limitTurn(diff, max);
}
