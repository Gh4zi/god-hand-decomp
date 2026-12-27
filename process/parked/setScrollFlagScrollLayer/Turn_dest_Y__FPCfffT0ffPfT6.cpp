/* 85%. The same as Turn_dest, twice; beside it the angle of the first half has $f12 from the start in the game, here $f1. */
void Turn_dest_Y(const f32 *from, f32 rotX, f32 rotY, const f32 *to, f32 maxX, f32 maxY, f32 *pRotX, f32 *pRotY) {
    f32 x = to[0] - from[0];
    f32 z = to[2] - from[2];
    f32 y = to[1] - from[1];
    f32 length = capVu0MagnitudeXZ(from, to);
    f32 diff = getAng(x, z) - rotX;
    NORMALIZE_ANG(diff);
    *pRotX = limitTurn(diff, maxX);
    diff = getAng(y, -length) - rotY;
    NORMALIZE_ANG(diff);
    *pRotY = limitTurn(diff, maxY);
}
