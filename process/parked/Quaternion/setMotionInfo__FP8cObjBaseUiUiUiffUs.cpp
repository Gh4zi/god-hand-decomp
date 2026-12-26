/* 78%. All of it is there. Open: the loop over the parts (isPartsTurned) and the flow of the chain of tracks. Next: compile with resetMotionPose and calcMotion settled, look at the blocks one by one. */
int setMotionInfo(cObjBase *obj, u32 no, u32 seq, u32 blend, f32 speed, f32 frame, u16 mode) {
    MOTION_DATA *motion = (MOTION_DATA *)no;
    obj->field_0x428 = motion;
    if (mode & 4) {
        obj->field_0x430 = (motion->m_FrameNum - 1) - frame;
    } else {
        obj->field_0x430 = frame;
    }
    obj->field_0x434 = mode;
    obj->field_0x440 = 1.0f;
    obj->field_0x444 = speed;
    if (mode & 4) {
        obj->field_0x444 = -speed;
    }
    f32 time = blend;
    if (Sys.m_FrameRate == 1) {
        time *= 2.0f;
    }
    obj->field_0x436 = 0;
    obj->field_0x43c = obj->field_0x438 = time;
    if (isSeqData((SEQ_DATA_HEADER_1 *)seq)) {
        obj->field_0x42c = (SEQ_DATA_HEADER_1 *)seq;
    } else {
        obj->field_0x42c = 0;
    }
    obj->field_0x310.set(0.0f, 0.0f, 0.0f);
    obj->field_0x320 = obj->field_0x310;
    obj->field_0x330 = obj->field_0x310 - obj->field_0x320;
    obj->field_0x340.set(0.0f, 0.0f, 0.0f);
    obj->field_0x350 = obj->field_0x340;
    obj->field_0x360 = (const f32 *)(obj->field_0x340 - obj->field_0x350);
    if (blend == 0) {
        obj->m_BlendRate = 0.0f;
        resetMotionPose(obj);
    } else {
        int num = obj->m_PartsNum;
        for (int i = 0; i < num; i++) {
            cParts *parts = obj->getParts(i);
            if (isPartsTurned(parts)) {
                bitOff(parts->m_PartsFlag, cParts::PARTS_TURN_Y);
                parts->calcWorldMtx(obj->m_ModelFlag);
                bitOn(parts->m_PartsFlag, cParts::PARTS_TURN_Y);
            }
            cMatrix inv;
            MtxInverse(inv, parts->m_pParentParts->m_Mtx);
            sceVu0MulMatrix(parts->m_BlendMtx, inv, parts->m_Mtx);
        }
        obj->m_BlendRate = 1.0f;
        resetMotionPose(obj);
    }
    int mirror = (obj->field_0x434 >> 1) & 1;
    if (!obj->field_0x428 || memcmp(obj->field_0x428, "mtb3", 4) != 0) {
        return 0;
    }
    initMotionCurves(obj);
    if (speed <= frame) {
        motion = (MOTION_DATA *)obj->field_0x428;
        MOTION_TRACK *track = motion->m_Track;
        frame -= speed;
        if (track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_X) {
            obj->field_0x310.x = getMotionCurve(&obj->m_RotCurve[0], motion, track++, frame);
        } else {
            obj->field_0x310.x = 0.0f;
        }
        if (track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_Y) {
            obj->field_0x310.y = getMotionCurve(&obj->m_RotCurve[1], motion, track++, frame);
        } else {
            obj->field_0x310.y = 0.0f;
        }
        if (track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_Z) {
            obj->field_0x310.z = getMotionCurve(&obj->m_RotCurve[2], motion, track++, frame);
        } else {
            obj->field_0x310.z = 0.0f;
        }
        if (mirror) {
            obj->field_0x310.x = -obj->field_0x310.x;
        }
        if (track->m_PartsNo == -1 && track->m_No == TRACK_TURN_X) {
            obj->field_0x340.x = MotionTrackFunc[track->m_Type](motion, track++, frame);
        } else {
            obj->field_0x340.x = 0.0f;
        }
        if (track->m_PartsNo == -1 && track->m_No == TRACK_TURN_Y) {
            obj->field_0x340.y = MotionTrackFunc[track->m_Type](motion, track++, frame);
        } else {
            obj->field_0x340.y = 0.0f;
        }
        if (track->m_PartsNo == -1 && track->m_No == TRACK_TURN_Z) {
            obj->field_0x340.z = MotionTrackFunc[track->m_Type](motion, track++, frame);
        } else {
            obj->field_0x340.z = 0.0f;
        }
        if (track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_X) {
            obj->field_0x370.x = MotionTrackFunc[track->m_Type](motion, track++, frame);
        } else {
            obj->field_0x370.x = 1.0f;
        }
        if (track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_Y) {
            obj->field_0x370.y = MotionTrackFunc[track->m_Type](motion, track++, frame);
        } else {
            obj->field_0x370.y = 1.0f;
        }
        if (track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_Z) {
            obj->field_0x370.z = MotionTrackFunc[track->m_Type](motion, track, frame);
        } else {
            obj->field_0x370.z = 1.0f;
        }
    }
    if (mode & 0x40) {
        obj->field_0x320 = obj->field_0x310;
    }
    obj->m_IK.setMotion(obj, (MOTION_DATA *)obj->field_0x428);
    return 1;
}
