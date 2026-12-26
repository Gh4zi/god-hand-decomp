/* 53%, 90 of 100. The smallest of three alike (Key8, Key16). The flow is right only with the two goto. Open: behind `between` the game makes the address of key[i] anew from i * 16 (addu a0, a0, t2) and loads the frame again,
   ours uses the pointer of the loop; the two `return key[i].m_Value` of the loops are separate in the game. Excluded: break, while (1), exit first, nested loops, key[i] through a pointer, now as a local or not. */
f32 getTrackKeyFloat(void *pMotion, MOTION_TRACK *track, f32 frame) {
    TRACK_KEY_FLOAT *key = (TRACK_KEY_FLOAT *)((u8 *)pMotion + track->m_Offset);
    u32 num = track->m_KeyNum;
    u32 i;
    for (i = 0; i < num; i++) {
        f32 now = key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value;
        }
        if (!(now < frame)) {
            goto found;
        }
    }
    return key[num - 1].m_Value;
found:
    u32 no = i - 1;
    for (; i < num; i++) {
        f32 now = key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value;
        }
        if (!(now < frame)) {
            goto between;
        }
    }
    return key[no].m_Value;
between:
    f32 from = key[no].m_Frame;
    f32 to = key[i].m_Frame;
    f32 t = (frame - from) / (to - from);
    return hermiteTrack(t, key[no].m_Value, key[i].m_Value, key[no].m_SpeedOut, key[i].m_SpeedIn);
}
