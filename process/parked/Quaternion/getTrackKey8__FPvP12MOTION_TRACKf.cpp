/* 98.92%, 185 of 185. Only the order of two add.s near the end differs: the game adds t to (t3 - t2 - t2) before the sum with `from`, ours one place later.
   getTrackKey16 and getTrackKeyFloat match in this form. Excluded: every order of the four values and speeds as locals, five ways to work out t, hermite() for hermiteTrack(), permute.py (4 minutes).
   Next idea: another order of the terms in hermiteTrack that keeps the two others */
/* FAKE: the goto. Two loops that end at their first key behind the frame give another code with break */
f32 getTrackKey8(void *pMotion, MOTION_TRACK *track, f32 frame) {
    TRACK_KEY8_HEAD *head = (TRACK_KEY8_HEAD *)((u8 *)pMotion + track->m_Offset);
    TRACK_KEY8 *key = head->m_Key;
    f32 base = unpackF16(head->m_Base);
    f32 scale = unpackF16(head->m_Scale);
    u32 num = track->m_KeyNum;
    f32 now = 0.0f;
    f32 from;
    u32 i;
    u32 no;
    u32 next;
    for (i = 0; i < num; i++) {
        now += key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
            from = now - key[i].m_Frame;
            no = i - 1;
            goto found;
        }
    }
    return key[num - 1].m_Value * scale + base;
found:
    now = from;
    for (i = no + 1; i < num; i++) {
        now += key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
            next = i;
            goto between;
        }
    }
    return key[no].m_Value * scale + base;
between:
    F32X4 half;
    F32X4 speed;
    speed.half[0] = head->m_SpeedInBase;
    speed.half[1] = head->m_SpeedInScale;
    speed.half[2] = head->m_SpeedOutBase;
    speed.half[3] = head->m_SpeedOutScale;
    half = speed;
    unpackF16x4(speed, half);
    f32 inBase = speed.f[0];
    f32 inScale = speed.f[1];
    f32 outBase = speed.f[2];
    f32 outScale = speed.f[3];
    f32 t = (frame - from) / (now - from);
    f32 a = key[no].m_Value * scale + base;
    f32 b = key[next].m_Value * scale + base;
    f32 d = key[next].m_SpeedIn * inScale + inBase;
    f32 c = key[no].m_SpeedOut * outScale + outBase;
    return hermiteTrack(t, a, b, c, d);
}
