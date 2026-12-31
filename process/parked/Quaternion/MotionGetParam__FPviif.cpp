/* 71%, 44 of 45. The game loads m_TrackNum again in each round (MotionIsHaveParam beside it does not), ours keeps it in a register: the pass gcse takes it out (PRE), as no way from the call leads back into the loop. Excluded: while, continue, result in a local, other forms of the last switch, pointer to the function in a local. */
f32 MotionGetParam(void *pMotion, int partsNo, int no, f32 frame) {
    MOTION_DATA *motion = (MOTION_DATA *)pMotion;
    if (motion) {
        MOTION_TRACK *track = motion->m_Track;
        for (u32 i = 0; i < motion->m_TrackNum; i++, track++) {
            if (track->m_PartsNo == partsNo && (no == -1 || track->m_No == no)) {
                return MotionTrackFunc[track->m_Type](motion, track, frame);
            }
        }
    }
    switch (no) {
    default:
        return 0.0f;
    case TRACK_SCALE_X:
    case TRACK_SCALE_Y:
    case TRACK_SCALE_Z:
        return 1.0f;
    }
}
