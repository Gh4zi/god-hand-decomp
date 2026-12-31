/* 97.0%: only in the second arm lwc1 $f0, 0($a0) stands in front of the second addu, in the game behind it. First arm right: the right side is read first, both are stored behind it.
   Excluded: all pairs of seven forms of both arms, 4 minutes of tools/permute.py. Next: the index of the second arm as a variable of its own. */
void SdePanVolGet(unsigned short ang, float *left, float *right) {
    int turn = ang / 360;
    int no = ang % 360;

    if (turn & 1) {
        no = 360 - no;
        float l = Sde_pan_tbl[no][0];
        float r = -Sde_pan_tbl[no][1];
        *left = l;
        *right = r;
    } else {
        float l = Sde_pan_tbl[no][0];
        float r = Sde_pan_tbl[no][1];
        *left = l;
        *right = r;
    }
}
