/* 80%, 177 of 179. Only the number rounded up differs: cvt.w.s f0,x; cvt.s.w f1,f0; mfc1 s1,f0; c.eq.s; C++ always goes through mfc1; mtc1 (asm_trunc.md, asm_conv_review.md: one place, no helper allowed). */
f32 getMotionCurve(MOTION_CURVE *curve, void *pMotion, MOTION_TRACK *track, f32 frame) {
    if (curve->m_Type == TRACK_CONST) {
        return curve->m_From;
    }
    bool isNew = false;
    u32 no = 0;
    if (!(frame < 0.0f)) {
        no = (int)frame;
        if ((int)no != frame) {
            no++;
        }
    }
    if (frame < curve->m_FrameFrom) {
        initMotionCurve(curve, pMotion, track);
    }
    switch (curve->m_Type) {
    case TRACK_KEY_8:
        while (curve->m_FrameTo < no) {
            TRACK_KEY8 *key = (TRACK_KEY8 *)curve->m_pKey;
            isNew = true;
            curve->m_FrameFrom = curve->m_FrameTo;
            curve->m_pKey = &key[1];
            curve->m_FrameTo += key[1].m_Frame;
        }
        break;
    case TRACK_KEY_16:
        while (curve->m_FrameTo < no) {
            TRACK_KEY16 *key = (TRACK_KEY16 *)curve->m_pKey;
            isNew = true;
            curve->m_pKey = &key[1];
            curve->m_FrameFrom = curve->m_FrameTo;
            curve->m_FrameTo = key[1].m_Frame;
        }
        break;
    case TRACK_KEY_F:
        while (curve->m_FrameTo < no) {
            TRACK_KEY_FLOAT *key = (TRACK_KEY_FLOAT *)curve->m_pKey;
            isNew = true;
            curve->m_pKey = &key[1];
            curve->m_FrameFrom = curve->m_FrameTo;
            curve->m_FrameTo = key[1].m_Frame;
        }
        break;
    }
    if (isNew) {
        readMotionCurveKeys(curve);
    }
    if (curve->m_FrameFrom == frame) {
        return curve->m_From;
    }
    if (curve->m_FrameTo == frame) {
        return curve->m_To;
    }
    switch (curve->m_Type) {
    case TRACK_KEY_8:
    case TRACK_KEY_16:
    case TRACK_KEY_F:
        return hermite((frame - curve->m_FrameFrom) / (curve->m_FrameTo - curve->m_FrameFrom), curve->m_From, curve->m_To, curve->m_SpeedFrom, curve->m_SpeedTo);
    }
    return curve->m_From;
}
