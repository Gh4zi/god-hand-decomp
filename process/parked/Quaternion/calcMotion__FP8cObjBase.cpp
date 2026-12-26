/* 86%, 604 of 616. Next: `swap` and `turn` as in initMotionCurves (an int set to 0, then isFlagClear in an if: that one matched with it), the tracks that are skipped in nested ifs. */
void calcMotion(cObjBase *obj) {
    MOTION_DATA *motion = (MOTION_DATA *)obj->field_0x428;
    MOTION_TRACK *track = motion->m_Track;
    f32 frame = obj->field_0x430;
    int mirror = (obj->field_0x434 >> 1) & 1;
    if (track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_X) {
        obj->field_0x310.x = getMotionCurve(&obj->m_RotCurve[0], motion, track++, frame);
    } else {
        obj->field_0x310.x = 0.0f;
    }
    if (mirror) {
        obj->field_0x310.x = -obj->field_0x310.x;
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
    Adjust_theta_vec(obj->field_0x340);
    if (mirror) {
        obj->field_0x340.y = -obj->field_0x340.y;
        obj->field_0x340.z = -obj->field_0x340.z;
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
        obj->field_0x370.z = MotionTrackFunc[track->m_Type](motion, track++, frame);
    } else {
        obj->field_0x370.z = 1.0f;
    }

    int num = obj->m_PartsNum;
    for (int i = 0; i < num; i++) {
        cParts *own = obj->getParts(i);
        cParts *parts = own;
        if (parts->m_PartsFlag & 0x2000) {
            parts->m_PartsFlag |= 0x400000;
        }
        if (parts->m_PartsFlag & 0x8000) {
            parts->m_PartsFlag |= 0x200000;
        }
        bool swap = mirror && parts->m_pLinked && !(parts->m_PartsFlag & 0x800000);
        bool turn = mirror && own->m_pLinked && !(own->m_PartsFlag & 0x800000) && !(own->m_PartsFlag & 0x2000000) && !(own->m_PartsFlag & 0x1000000);
        if (swap) {
            parts = own->m_pLinked;
        }
        parts->m_PartsFlag &= ~(1 << cParts::PARTS_MOVED);
        if (parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION)) {
            while (track->m_PartsNo == i) {
                track++;
            }
            continue;
        }
        if (!(parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION_POS))) {
            if (track->m_PartsNo == i && track->m_No == TRACK_POS_X) {
                parts->m_pLocalPos->x = MotionTrackFunc[track->m_Type](motion, track++, frame);
                if (swap) {
                    parts->m_pLocalPos->x = -parts->m_pLocalPos->x;
                }
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (obj->m_BlendRate > 0.0f && !(parts->m_PartsFlag & (1 << cParts::PARTS_NO_BLEND))) {
                parts->m_pLocalPos->x = parts->field_0xe0.x;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_POS_Y) {
                parts->m_pLocalPos->y = MotionTrackFunc[track->m_Type](motion, track++, frame);
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (obj->m_BlendRate > 0.0f && !(parts->m_PartsFlag & (1 << cParts::PARTS_NO_BLEND))) {
                parts->m_pLocalPos->y = parts->field_0xe0.y;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_POS_Z) {
                parts->m_pLocalPos->z = MotionTrackFunc[track->m_Type](motion, track++, frame);
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (obj->m_BlendRate > 0.0f && !(parts->m_PartsFlag & (1 << cParts::PARTS_NO_BLEND))) {
                parts->m_pLocalPos->z = parts->field_0xe0.z;
            }
        } else {
            if (track->m_PartsNo == i && track->m_No == TRACK_POS_X) {
                track++;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_POS_Y) {
                track++;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_POS_Z) {
                track++;
            }
        }
        if (!flagTest(parts->m_PartsFlag, cParts::PARTS_NO_MOTION_ROT)) {
            if (track->m_PartsNo == i && track->m_No == TRACK_ROT_X) {
                parts->m_Rot.x = getMotionCurve(&parts->m_RotCurve[0], motion, track++, frame);
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (!flagTest(parts->m_PartsFlag, cParts::PARTS_KEEP_ROT)) {
                parts->m_Rot.x = 0.0f;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_ROT_Y) {
                parts->m_Rot.y = getMotionCurve(&parts->m_RotCurve[1], motion, track++, frame);
                if (turn) {
                    parts->m_Rot.y = -parts->m_Rot.y;
                }
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (!flagTest(parts->m_PartsFlag, cParts::PARTS_KEEP_ROT)) {
                parts->m_Rot.y = 0.0f;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_ROT_Z) {
                parts->m_Rot.z = getMotionCurve(&parts->m_RotCurve[2], motion, track++, frame);
                if (turn) {
                    parts->m_Rot.z = -parts->m_Rot.z;
                }
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            } else if (!flagTest(parts->m_PartsFlag, cParts::PARTS_KEEP_ROT)) {
                parts->m_Rot.z = 0.0f;
            }
        } else {
            if (track->m_PartsNo == i && track->m_No == TRACK_ROT_X) {
                track++;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_ROT_Y) {
                track++;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_ROT_Z) {
                track++;
            }
        }
        if (!(parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION_SCALE))) {
            if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_X) {
                parts->m_Scale.x = MotionTrackFunc[track->m_Type](motion, track++, frame);
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_Y) {
                parts->m_Scale.y = MotionTrackFunc[track->m_Type](motion, track++, frame);
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_Z) {
                parts->m_Scale.z = MotionTrackFunc[track->m_Type](motion, track++, frame);
                parts->m_PartsFlag |= 1 << cParts::PARTS_MOVED;
            }
        } else {
            if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_X) {
                track++;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_Y) {
                track++;
            }
            if (track->m_PartsNo == i && track->m_No == TRACK_SCALE_Z) {
                track++;
            }
        }
    }
}
