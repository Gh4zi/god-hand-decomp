/* 84%, 182 of 185. See getTrackKeyFloat, the smallest one of the three. */
f32 getTrackKey8(void *pMotion, MOTION_TRACK *track, f32 frame) {
    TRACK_KEY8_HEAD *head = (TRACK_KEY8_HEAD *)((u8 *)pMotion + track->m_Offset);
    TRACK_KEY8 *key = head->m_Key;
    f32 base = unpackF16(head->m_Base);
    f32 scale = unpackF16(head->m_Scale);
    u32 num = track->m_KeyNum;
    f32 now = 0.0f;
    u32 i;
    for (i = 0; i < num; i++) {
        now += key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
            goto found;
        }
    }
    return key[num - 1].m_Value * scale + base;
found:
    f32 from = now - key[i].m_Frame;
    u32 no = i - 1;
    now = from;
    for (; i < num; i++) {
        now += key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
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
    f32 t = (frame - from) / (now - from);
    return hermiteTrack(t, key[no].m_Value * scale + base, key[i].m_Value * scale + base,
                        key[no].m_SpeedOut * speed.f[3] + speed.f[2], key[i].m_SpeedIn * speed.f[1] + speed.f[0]);
}
