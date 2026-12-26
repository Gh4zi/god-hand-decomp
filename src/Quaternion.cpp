/* The motions of the models, and rotations as four numbers. */
#include "Quaternion.h"
#include "ESLib.h"
#include "IK.h"
#include "Sys.h"
#include "bit.h"
#include "cGameObj.h"
#include "cObjBase.h"
#include "fpu.h"
#include "include_asm.h"
#include "libvu0.h"
#include "math.h"
#include "memory.h"
#include "motion.h"
#include "motion_math.h"
#include "mtx.h"
#include "range.h"

/* How the keys of a track are kept. A key has the number of the frame, the value and how fast the value changes in front of and behind it.
   GUESS: the names of these types and of their members */
struct TRACK_KEY8 {
    u8 m_Frame; /* since the key before */
    u8 m_Value;
    u8 m_SpeedIn;
    u8 m_SpeedOut;
};
struct TRACK_KEY8_HEAD {
    u16 m_Base; /* 0x0 all of them numbers of 16 bits, see F16toF32 */
    u16 m_Scale;
    u16 m_SpeedInBase;
    u16 m_SpeedInScale;
    u16 m_SpeedOutBase;
    u16 m_SpeedOutScale;
    TRACK_KEY8 m_Key[1];
};
struct TRACK_KEY16 {
    u16 m_Frame;
    u16 m_Value;
    u16 m_SpeedIn;
    u16 m_SpeedOut;
};
struct TRACK_KEY16_HEAD {
    f32 m_Base;
    f32 m_Scale;
    f32 m_SpeedInBase;
    f32 m_SpeedInScale;
    f32 m_SpeedOutBase;
    f32 m_SpeedOutScale;
    TRACK_KEY16 m_Key[1];
};
struct TRACK_KEY_FLOAT {
    u16 m_Frame;
    f32 m_Value;
    f32 m_SpeedIn;
    f32 m_SpeedOut;
};
/* a value for each frame */
struct TRACK_FRAME16 {
    f32 m_Base;
    f32 m_Scale;
    /* behind it u16 for each frame */
};

enum { /* MOTION_TRACK::m_Type */
    TRACK_CONST = 0,
    TRACK_KEY_8 = 1,
    TRACK_KEY_16 = 3,
    TRACK_FRAME_16 = 4,
    TRACK_KEY_F = 5
};

enum { /* MOTION_TRACK::m_No of a part; of the motion itself: rotation and position the other way round */
    TRACK_POS_X, TRACK_POS_Y, TRACK_POS_Z,
    TRACK_ROT_X, TRACK_ROT_Y, TRACK_ROT_Z,
    TRACK_SCALE_X, TRACK_SCALE_Y, TRACK_SCALE_Z
};
enum { /* MOTION_TRACK::m_No of the motion itself, m_PartsNo -1 */
    TRACK_MOVE_X, TRACK_MOVE_Y, TRACK_MOVE_Z,
    TRACK_TURN_X, TRACK_TURN_Y, TRACK_TURN_Z,
    TRACK_SIZE_X, TRACK_SIZE_Y, TRACK_SIZE_Z
};

f32 Ang_mult_late(f32 a, f32 b, f32 rate);
void Motion_seq_ctr(cObjBase *obj, SEQ_DATA_HEADER_1 *seq);
int isSeqData(SEQ_DATA_HEADER_1 *seq);

void resetMotionPose(cObjBase *obj);
void calcMotion(cObjBase *obj);
void initMotionCurves(cObjBase *obj);
void clearMotionCurve(MOTION_CURVE *curve);
void initMotionCurve(MOTION_CURVE *curve, void *pMotion, MOTION_TRACK *track);
f32 getMotionCurve(MOTION_CURVE *curve, void *pMotion, MOTION_TRACK *track, f32 frame);
void readMotionCurveKeys(MOTION_CURVE *curve);


/* t: 0 to 1; from the key behind a value to the next one */
inline f32 hermite(f32 t, f32 from, f32 to, f32 fromSpeed, f32 toSpeed) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    return from * (2.0f * t3 - 3.0f * t2 + 1.0f) + to * (-(2.0f * t3) + 3.0f * t2) + fromSpeed * (t3 - t2 - t2 + t) + toSpeed * (t3 - t2);
}

inline f32 hermiteTrack(f32 t, f32 from, f32 to, f32 fromSpeed, f32 toSpeed) {
    f32 t2 = t * t;
    f32 t3 = t2 * t;
    return (2.0f * t3 - 3.0f * t2) * from + from + to * (-(2.0f * t3) + 3.0f * t2) + fromSpeed * (t3 - t2 - t2 + t) + toSpeed * (t3 - t2);
}

/* does it or a part above it turn by m_TurnY? */
inline bool isPartsTurned(cParts *parts) {
    for (; parts; parts = parts->m_pParentParts) {
        if (parts->m_PartsFlag & (1 << cParts::PARTS_TURN_Y)) {
            return true;
        }
    }
    return false;
}

INCLUDE_ASM(setMotionInfo__FP8cObjBaseUiUiUiffUs);

INCLUDE_ASM(moveMotion__FP8cObjBase);

INCLUDE_ASM(resetMotionPose__FP8cObjBase);

void SetMotionStep(cObjBase *obj, f32 step) {
    if (obj->field_0x434 & 4) {
        step = -step;
    }
    obj->field_0x444 = step;
}

int changeMotion(cObjBase *obj, u32 no, u32 seq, u32 blend, f32 speed, f32 frame, u16 mode) {
    if ((u32)obj->field_0x428 != no || (u32)obj->field_0x42c != seq || obj->field_0x440 != (mode & 4 ? -speed : speed)) {
        setMotionInfo(obj, no, seq, blend, speed, frame, mode);
    }
    return moveMotion(obj);
}

INCLUDE_ASM(calcMotion__FP8cObjBase);

f32 getTrackConst(void *pMotion, MOTION_TRACK *track, f32 frame) {
    return track->m_Value;
}

INCLUDE_ASM(getTrackKey8__FPvP12MOTION_TRACKf);

f32 getTrackNone2(void *pMotion, MOTION_TRACK *track, f32 frame) {
    return 0.0f;
}

INCLUDE_ASM(getTrackKey16__FPvP12MOTION_TRACKf);

f32 getTrackFrame16(void *pMotion, MOTION_TRACK *track, f32 frame) {
    int no = (int)frame;
    int num = ((MOTION_DATA *)pMotion)->m_FrameNum;
    TRACK_FRAME16 *head = (TRACK_FRAME16 *)((u8 *)pMotion + track->m_Offset);
    u16 *value = (u16 *)(head + 1);
    if (no >= num - 1) {
        return value[num - 1] * head->m_Scale + head->m_Base;
    }
    f32 rate = frame - no;
    f32 now = value[no] * head->m_Scale + head->m_Base;
    f32 next = value[no + 1] * head->m_Scale + head->m_Base;
    if (track->m_No == TRACK_ROT_X || track->m_No == TRACK_ROT_Y || track->m_No == TRACK_ROT_Z) {
        return Ang_mult_late(next, now, rate);
    }
    return now * (1.0f - rate) + next * rate;
}

INCLUDE_ASM(getTrackKeyFloat__FPvP12MOTION_TRACKf);

f32 getTrackNone6(void *pMotion, MOTION_TRACK *track, f32 frame) {
    return 0.0f;
}

int MotionIsHaveParam(void *pMotion, int partsNo, int no) {
    MOTION_DATA *motion = (MOTION_DATA *)pMotion;
    if (!motion) {
        return 0;
    }
    MOTION_TRACK *track = motion->m_Track;
    for (u32 i = 0; i < motion->m_TrackNum; i++, track++) {
        if (track->m_PartsNo == partsNo && (no == -1 || track->m_No == no)) {
            return 1;
        }
    }
    return 0;
}

INCLUDE_ASM(MotionGetParam__FPviif);

void SetSeqSEBase(cObjBase *obj, int no) {
    obj->field_0x424 = no;
}

int GetSeqSEBase(cObjBase *obj) {
    return obj->field_0x424;
}

void initMotionCurves(cObjBase *obj) {
    MOTION_DATA *motion = (MOTION_DATA *)obj->field_0x428;
    MOTION_TRACK *track = motion->m_Track;
    int mirror = (obj->field_0x434 >> 1) & 1;
    if (track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_X) {
        initMotionCurve(&obj->m_RotCurve[0], motion, track++);
    } else {
        clearMotionCurve(&obj->m_RotCurve[0]);
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_Y) {
        initMotionCurve(&obj->m_RotCurve[1], motion, track++);
    } else {
        clearMotionCurve(&obj->m_RotCurve[1]);
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_MOVE_Z) {
        initMotionCurve(&obj->m_RotCurve[2], motion, track++);
    } else {
        clearMotionCurve(&obj->m_RotCurve[2]);
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_TURN_X) {
        track++;
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_TURN_Y) {
        track++;
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_TURN_Z) {
        track++;
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_X) {
        track++;
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_Y) {
        track++;
    }
    if (track->m_PartsNo == -1 && track->m_No == TRACK_SIZE_Z) {
        track++;
    }
    int num = obj->m_PartsNum;
    for (int i = 0; i < num; i++) {
        cParts *own = obj->getParts(i);
        cParts *parts = own;
        int swap = 0;
        if (mirror && parts->m_pLinked) {
            swap = isFlagClear(parts->m_PartsFlag, 0x800000);
        }
        if (swap) {
            parts = own->m_pLinked;
        }
        if (parts->m_PartsFlag & (1 << cParts::PARTS_NO_MOTION)) {
            while (track->m_PartsNo == i) {
                track++;
            }
            continue;
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_POS_X) {
            track++;
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_POS_Y) {
            track++;
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_POS_Z) {
            track++;
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_ROT_X) {
            initMotionCurve(&parts->m_RotCurve[0], motion, track++);
        } else {
            clearMotionCurve(&parts->m_RotCurve[0]);
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_ROT_Y) {
            initMotionCurve(&parts->m_RotCurve[1], motion, track++);
        } else {
            clearMotionCurve(&parts->m_RotCurve[1]);
        }
        if (track->m_PartsNo == i && track->m_No == TRACK_ROT_Z) {
            initMotionCurve(&parts->m_RotCurve[2], motion, track++);
        } else {
            clearMotionCurve(&parts->m_RotCurve[2]);
        }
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

void clearMotionCurve(MOTION_CURVE *curve) {
    curve->m_pHead = 0;
    curve->m_pKey = 0;
    curve->m_FrameFrom = 0;
    curve->m_FrameTo = 0;
}

void initMotionCurve(MOTION_CURVE *curve, void *pMotion, MOTION_TRACK *track) {
    curve->m_Type = track->m_Type;
    switch (curve->m_Type) {
    case TRACK_KEY_8: {
        TRACK_KEY8_HEAD *head = (TRACK_KEY8_HEAD *)((u8 *)pMotion + track->m_Offset);
        curve->m_pHead = head;
        curve->m_pKey = head->m_Key;
        if (track->m_KeyNum >= 2) {
            curve->m_pKey = &head->m_Key[1];
            curve->m_FrameFrom = 0;
            curve->m_FrameTo = head->m_Key[1].m_Frame;
            readMotionCurveKeys(curve);
        } else {
            curve->m_Type = TRACK_CONST;
            curve->m_From = 0.0f;
        }
        break;
    }
    case TRACK_KEY_16: {
        TRACK_KEY16_HEAD *head = (TRACK_KEY16_HEAD *)((u8 *)pMotion + track->m_Offset);
        curve->m_pHead = head;
        curve->m_pKey = head->m_Key;
        if (track->m_KeyNum >= 2) {
            curve->m_pKey = &head->m_Key[1];
            curve->m_FrameFrom = 0;
            curve->m_FrameTo = head->m_Key[1].m_Frame;
            readMotionCurveKeys(curve);
        } else {
            curve->m_Type = TRACK_CONST;
            curve->m_From = 0.0f;
        }
        break;
    }
    case TRACK_KEY_F: {
        TRACK_KEY_FLOAT *key = (TRACK_KEY_FLOAT *)((u8 *)pMotion + track->m_Offset);
        curve->m_pKey = key;
        if (track->m_KeyNum >= 2) {
            curve->m_pKey = &key[1];
            curve->m_FrameFrom = 0;
            curve->m_FrameTo = key[1].m_Frame;
            readMotionCurveKeys(curve);
        } else {
            curve->m_Type = TRACK_CONST;
            curve->m_From = 0.0f;
        }
        break;
    }
    case TRACK_CONST:
    default:
        curve->m_From = track->m_Value;
        break;
    }
}

INCLUDE_ASM(getMotionCurve__FP12MOTION_CURVEPvP12MOTION_TRACKf);

INCLUDE_ASM(readMotionCurveKeys__FP12MOTION_CURVE);

void Quaternion::SetRotationAxis(const cVec &axis, f32 ang) {
    ang *= 0.5f;
    f32 s = sinf(ang);
    x = axis.x * s;
    y = axis.y * s;
    z = axis.z * s;
    w = capVu0Cos(ang);
}

void Quaternion::AddRotationAxis(const cVec &axis, f32 ang) {
    ang *= 0.5f;
    Quaternion q;
    q.x = x;
    q.y = y;
    q.z = z;
    q.w = w;
    f32 s = capVu0Sin(ang);
    f32 c = capVu0Cos(ang);
    x = (axis.y * q.z - axis.z * q.y + axis.x * q.w) * s + c * q.x;
    y = (axis.z * q.x - axis.x * q.z + axis.y * q.w) * s + c * q.y;
    z = (axis.x * q.y - axis.y * q.x + axis.z * q.w) * s + c * q.z;
    w = (axis.x * q.x + axis.y * q.y + axis.z * q.z) * -s + c * q.w;
}

INCLUDE_ASM(SetRotationMatrix__10QuaternionRC7cMatrix);
