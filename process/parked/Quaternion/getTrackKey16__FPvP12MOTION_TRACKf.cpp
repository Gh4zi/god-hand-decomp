/* 50%, 134 of 141. See getTrackKeyFloat. */
f32 getTrackKey16(void *pMotion, MOTION_TRACK *track, f32 frame) {
    TRACK_KEY16_HEAD *head = (TRACK_KEY16_HEAD *)((u8 *)pMotion + track->m_Offset);
    TRACK_KEY16 *key = head->m_Key;
    f32 base = head->m_Base;
    f32 scale = head->m_Scale;
    u32 num = track->m_KeyNum;
    u32 i;
    for (i = 0; i < num; i++) {
        f32 now = key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
            goto found;
        }
    }
    return key[num - 1].m_Value * scale + base;
found:
    u32 no = i - 1;
    for (; i < num; i++) {
        f32 now = key[i].m_Frame;
        if (now == frame) {
            return key[i].m_Value * scale + base;
        }
        if (!(now < frame)) {
            goto between;
        }
    }
    return key[no].m_Value * scale + base;
between:
    f32 from = key[no].m_Frame;
    f32 to = key[i].m_Frame;
    f32 t = (frame - from) / (to - from);
    return hermiteTrack(t, key[no].m_Value * scale + base, key[i].m_Value * scale + base,
                        key[no].m_SpeedOut * head->m_SpeedOutScale + head->m_SpeedOutBase, key[i].m_SpeedIn * head->m_SpeedInScale + head->m_SpeedInBase);
}
