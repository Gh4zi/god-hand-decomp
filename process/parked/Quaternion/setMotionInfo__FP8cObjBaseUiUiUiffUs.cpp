/* 99.06%, 426 of 426. In `Sys.m_FrameRate == 1` the 1 is in $a0 and the byte in $v1, the game has them the other way round; everything else is right.
   Excluded: 1 == x, a local, switch, != with else, time += time, another place for m_FrameRate, permute.py (3 minutes). Next idea: another type for blend or for the conversion to f32 */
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
    obj->field_0x438 = obj->field_0x43c = time;
    if (isSeqData((SEQ_DATA_HEADER_1 *)seq)) {
        obj->field_0x42c = (SEQ_DATA_HEADER_1 *)seq;
    } else {
        obj->field_0x42c = 0;
    }
    obj->field_0x310.x = 0.0f;
    obj->field_0x310.y = 0.0f;
    obj->field_0x310.z = 0.0f;
    obj->field_0x320 = obj->field_0x310;
    obj->field_0x330 = obj->field_0x310 - obj->field_0x320;
    obj->field_0x340.x = 0.0f;
    obj->field_0x340.y = 0.0f;
    obj->field_0x340.z = 0.0f;
    obj->field_0x350 = obj->field_0x340;
    obj->field_0x360 = (const f32 *)(obj->field_0x340 - obj->field_0x350);
    if (blend == 0) {
        obj->m_BlendRate = 0.0f;
        resetMotionPose(obj);
    } else {
        int num = obj->m_PartsNum;
        for (int i = 0; i < num; i++) {
            cParts *parts = obj->getParts(i);
            bool turned = false;
            for (cParts *p = parts; p; p = p->m_pParentParts) {
                turned = isFlag(p->m_PartsFlag, 1 << cParts::PARTS_TURN_Y);
                if (turned) {
                    break;
                }
            }
            if (turned) {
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
        MOTION_DATA *now = (MOTION_DATA *)obj->field_0x428;
        MOTION_TRACK *track = now->m_Track;
        frame -= speed;
        obj->field_0x310.x = track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_X ? getMotionCurve(&obj->m_RotCurve[0], now, track++, frame) : 0.0f;
        obj->field_0x310.y = track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_Y ? getMotionCurve(&obj->m_RotCurve[1], now, track++, frame) : 0.0f;
        obj->field_0x310.z = track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_Z ? getMotionCurve(&obj->m_RotCurve[2], now, track++, frame) : 0.0f;
        if (mirror) {
            obj->field_0x310.x = -obj->field_0x310.x;
        }
        obj->field_0x340.x = track->m_PartsNo == -1 && track->m_No == TRACK_TURN_X ? MotionTrackFunc[track->m_Type](now, track++, frame) : 0.0f;
        obj->field_0x340.y = track->m_PartsNo == -1 && track->m_No == TRACK_TURN_Y ? MotionTrackFunc[track->m_Type](now, track++, frame) : 0.0f;
        obj->field_0x340.z = track->m_PartsNo == -1 && track->m_No == TRACK_TURN_Z ? MotionTrackFunc[track->m_Type](now, track++, frame) : 0.0f;
        obj->field_0x370.x = track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_X ? MotionTrackFunc[track->m_Type](now, track++, frame) : 1.0f;
        obj->field_0x370.y = track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_Y ? MotionTrackFunc[track->m_Type](now, track++, frame) : 1.0f;
        obj->field_0x370.z = track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_Z ? MotionTrackFunc[track->m_Type](now, track, frame) : 1.0f;
    }
    if (mode & 0x40) {
        obj->field_0x320 = obj->field_0x310;
    }
    obj->m_IK.setMotion(obj, (MOTION_DATA *)obj->field_0x428);
    return 1;
}
