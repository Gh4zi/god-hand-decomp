/* 86.29%, 423 instructions, 422 in the game; as first written plus `track++` inside of the calls. Stuck: the address of mtx (sp+0x20) stays in one saved register ($s2) for the whole
   function; the game has it in $s0 up to MtxSetTrans and makes it anew (`addiu a1,sp,0x20`) for each product behind it. Next: the same cause in cAreaCamManager::calcLookAtRate, cCamera::updateView, update;
   then the order of the three stores of up.normalize() and the loads of the interpolation. Excluded: an inline function for the track. */
void cMotCamera::moveMotion() {
    MOTION_DATA *motion = m_pMotion;
    MOTION_TRACK *track = motion->m_Track;
    cVec eye;
    cVec target;
    eye.x = MotionTrackFunc[track->m_Type](motion, track++, m_Frame);
    eye.y = MotionTrackFunc[track->m_Type](motion, track++, m_Frame);
    eye.z = MotionTrackFunc[track->m_Type](motion, track++, m_Frame);
    target.x = MotionTrackFunc[track->m_Type](motion, track++, m_Frame);
    target.y = MotionTrackFunc[track->m_Type](motion, track++, m_Frame);
    target.z = MotionTrackFunc[track->m_Type](motion, track++, m_Frame);
    f32 roll = MotionTrackFunc[track->m_Type](motion, track++, m_Frame);
    f32 fov = MotionTrackFunc[track->m_Type](motion, track, m_Frame);

    cMatrix mtx;
    MtxInitRotVec(mtx, m_OffsetRot, 0);
    if (m_pParts && (m_Flag & (1 << FLAG_POS_ONLY))) {
        MtxSetTrans(mtx, m_Offset + m_pParts->getWorldTranslation());
    } else {
        MtxSetTrans(mtx, m_Offset);
    }
    if (m_pParts && !(m_Flag & (1 << FLAG_POS_ONLY))) {
        target *= m_pParts->m_Mtx;
        eye *= m_pParts->m_Mtx;
    }
    target *= mtx;
    eye *= mtx;
    cVec rot = calcRotation(eye, target);
    cMatrix rollMtx;
    MtxInitRotZ(rollMtx, roll);
    cVec up = rollMtx * cVec(0.0f, 1.0f, 0.0f);
    VecRotVec(up, up, rot, 0);
    up = up.normalize();
    if (m_InterpTime) {
        f32 rate = 1.0f / (m_InterpTime + 1);
        f32 old = 1.0f - rate;
        eye.x = rate * eye.x + old * m_Pos.x;
        eye.y = rate * eye.y + old * m_Pos.y;
        eye.z = rate * eye.z + old * m_Pos.z;
        target.x = rate * target.x + old * m_Target.x;
        target.y = rate * target.y + old * m_Target.y;
        target.z = rate * target.z + old * m_Target.z;
        up.x = rate * up.x + old * m_InterpUp.x;
        up.y = rate * up.y + old * m_InterpUp.y;
        up.z = rate * up.z + old * m_InterpUp.z;
        fov = rate * fov + old * m_Fov;
        up = up.normalize();
        m_InterpTime--;
    }
    m_Rot = rot;
    m_Pos = eye;
    m_Target = target;
    m_Fov = fov;
    m_Up = up;
    update();
    m_Flag |= 1 << FLAG_MOVED;
    m_Frame += m_Speed * Sys.m_FrameRate * 0.5f;
    if (m_Frame >= m_pMotion->m_FrameNum) {
        m_Flag |= 1 << FLAG_END;
        if (m_Flag & (1 << FLAG_LEAVE)) {
            setMode(MODE_NONE);
        } else {
            m_Frame -= m_Speed * Sys.m_FrameRate * 0.5f;
        }
    }
}
