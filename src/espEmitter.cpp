#include <new>
#include <string.h>
#include "espEmitter.h"
#include "include_asm.h"
#include "fpu.h"
#include "moji.h"
#include "libvu0.h"
#include "rnd.h"

enum {
    EMITTER_NUM = 0x100
};

struct EMITTER_BUF {
    u8 data[0x260]; /* the largest class of an emitter has room in it */
} __attribute__((aligned(16)));

/* the memory of all emitters, and a bit for each: it is there; it is removed; it was removed one frame ago */
extern EMITTER_BUF g_EmitterBuf[EMITTER_NUM];
extern u32 g_EmitterUsed[EMITTER_NUM / 32];
extern u32 g_EmitterKill[EMITTER_NUM / 32];
extern u32 g_EmitterKillOld[EMITTER_NUM / 32];

inline int getBit(int flag, int no) { return (flag >> no) & 1; }

inline espEmitter *getEmitter(int no) { return (espEmitter *)&g_EmitterBuf[no]; }

template <class T>
T *createEmitter(void *pBuf) {
    return new (pBuf) T;
}

inline espEmitter *createEmitter(void *pBuf, u8 id) {
    espEmitter *pEmitter;
    switch (id) {
    case 0:
        pEmitter = createEmitter<espEmitter>(pBuf);
        pEmitter->m_Id = id;
        return pEmitter;
    case 1:
        pEmitter = createEmitter<espEmitter01>(pBuf);
        pEmitter->m_Id = id;
        return pEmitter;
    case 2:
        pEmitter = createEmitter<espEmitter02>(pBuf);
        pEmitter->m_Id = id;
        return pEmitter;
    case 3:
        pEmitter = createEmitter<espEmitter03>(pBuf);
        pEmitter->m_Id = id;
        return pEmitter;
    default:
        pEmitter = createEmitter<espEmitter>(pBuf);
        pEmitter->m_Id = id;
        return pEmitter;
    }
}

void InitEmitterWork() {
    memset(g_EmitterBuf, 0, sizeof(g_EmitterBuf));
    memset(g_EmitterUsed, 0, sizeof(g_EmitterUsed));
    memset(g_EmitterKill, 0, sizeof(g_EmitterKill));
    memset(g_EmitterKillOld, 0, sizeof(g_EmitterKillOld));
}

INCLUDE_ASM(PullEmitter__FUc);

void PushEmitter(espEmitter *pEmitter) {
    u32 no = ((u32)pEmitter - (u32)g_EmitterBuf) / sizeof(EMITTER_BUF);
    bitOnTop(g_EmitterKill, no);
}

INCLUDE_ASM(MoveEmitter__Fv);

void EmitterAllKill() {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i) && !bitCkTop(g_EmitterKill, i) && !bitCkTop(g_EmitterKillOld, i)) {
            espEmitter *pEmitter = getEmitter(i);
            pEmitter->kill();
        }
    }
}

void KillEventEmitter() {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i) && !bitCkTop(g_EmitterKill, i) && !bitCkTop(g_EmitterKillOld, i)) {
            espEmitter *pEmitter = getEmitter(i);
            if ((pEmitter->m_ParamFlag & tagEFF_PARAM::FLAG_EVENT) && pEmitter->m_DataType != eEffDataType_D7) {
                pEmitter->kill();
            }
        }
    }
}

void KillEmitterOf(cObj *pOwner, int ownerId) {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i) && !bitCkTop(g_EmitterKill, i) && !bitCkTop(g_EmitterKillOld, i)) {
            espEmitter *pEmitter = getEmitter(i);
            pEmitter->killOf(pOwner, ownerId);
        }
    }
}

void KillEmitterOfType(eEffDataType type, int mode) {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i) && !bitCkTop(g_EmitterKill, i) && !bitCkTop(g_EmitterKillOld, i)) {
            espEmitter *pEmitter = getEmitter(i);
            if ((mode == 0 && pEmitter->m_DataType == type) || (mode == 1 && pEmitter->m_DataType != type)) {
                pEmitter->kill();
            }
        }
    }
}

void KillEmitterOfFlag(int flag, int mode) {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i) && !bitCkTop(g_EmitterKill, i) && !bitCkTop(g_EmitterKillOld, i)) {
            espEmitter *pEmitter = getEmitter(i);
            if ((mode == 1 && (pEmitter->m_ParamFlag & flag)) || (mode == 0 && !(pEmitter->m_ParamFlag & flag))) {
                pEmitter->kill();
            }
        }
    }
}

void KillEmitter(eEffDataType type, eEffId id) {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i) && !bitCkTop(g_EmitterKill, i) && !bitCkTop(g_EmitterKillOld, i)) {
            espEmitter *pEmitter = getEmitter(i);
            if (pEmitter->m_DataType == type && pEmitter->m_EffId == id) {
                pEmitter->kill();
            }
        }
    }
}

void espEmitter::initEsp(espBase *pEsp) {
    if (m_pEst->m_RandSeed) {
        m_RandSeed = irand(&m_RandSeed);
    } else {
        m_RandSeed = irand();
    }
    int endFrame = 0;
    if (m_EndFrame) {
        endFrame = (u16)(m_EndFrame - (int)m_FrameCnt);
        if (endFrame == 0) {
            endFrame = 1;
        }
    }
    pEsp->init(this, m_pEst, &m_Param, m_EffId, m_pObj, m_pOwner, m_OwnerId, m_ParamFlag, m_DataType, m_Flag, m_RandSeed, endFrame);
}

INCLUDE_ASM(init__7espBaseP5cNodeP8EST_DATAP12tagEFF_PARAMiP4cObjT5iiiiUiUs);

espEmitter::espEmitter()
    : cNode(0, 0), m_pParts(0), m_pObj(0), m_pOwner(0), m_OwnerId(0), m_Flag(0), m_SpeedX(0.0f), m_SpeedY(0.0f), m_SpeedZ(0.0f), m_RotSpeedX(0.0f), m_RotSpeedY(0.0f), m_RotSpeedZ(0.0f), m_SpeedPosX(0.0f), m_SpeedPosY(0.0f), m_SpeedPosZ(0.0f), m_PartsPosX(0.0f), m_PartsPosY(0.0f), m_PartsPosZ(0.0f), m_TransSpeedX(0.0f), m_TransSpeedY(0.0f), m_TransSpeedZ(0.0f), m_TransAccelX(0.0f), m_TransAccelY(0.0f), m_TransAccelZ(0.0f), m_OffsetX(0.0f), m_OffsetY(0.0f), m_OffsetZ(0.0f), m_Accel(0.0f), m_SpeedKeep(0.0f), m_Gravity(0.0f), m_Interval(0.0f),
      m_Timer(0.0f), field_0x184(0), m_StartFrame(0), m_LastFrame(0), m_DetachCnt(0), m_EffId(0), m_Id(0), m_MakeCnt(1.0f) {
    m_Accel = 0.0f;
    m_SpeedKeep = 0.0f;
    m_Gravity = 0.0f;
    field_0x230 = 0;
}

espEmitter::~espEmitter() {
}

void espEmitter::kill() {
    m_Flag |= FLAG_END;
}

void espEmitter::setEndFrame(int frame, int mode) {
    u16 end = frame;
    if (m_EndFrame == 0) {
        m_EndFrame = end;
        return;
    }
    int count = (int)m_FrameCnt;
    int rest = m_EndFrame - (u16)count;
    if (mode == 1 || (mode == 0 && rest < end)) {
        m_EndFrame = end + count;
    }
}

void espEmitter::setEst(EST_DATA *pEst) {
    m_pEst = pEst;
    m_StartFrame = pEst->m_StartFrame + m_Param.field_0x4d;
    u16 last = pEst->m_LastFrame;
    m_LastFrame = last;
    if (m_LastFrame > 0) {
        m_LastFrame = last + m_Param.field_0x4d;
    }
}

INCLUDE_ASM(Move__10espEmitter);

void espEmitter::stepRot() {
    cVec rot = getLocalRotation();
    f32 rate = getMoveRate();
    if (rate >= m_pEst->m_Emitter.m_RotKeepStart) {
        m_RotSpeedX *= m_pEst->m_Emitter.m_RotKeep[0];
        m_RotSpeedY *= m_pEst->m_Emitter.m_RotKeep[1];
        m_RotSpeedZ *= m_pEst->m_Emitter.m_RotKeep[2];
        Adjust_theta_vec(rot);
    }
    if (rate >= m_pEst->m_Emitter.m_RotStart) {
        cVec speed(m_RotSpeedX, m_RotSpeedY, m_RotSpeedZ);
        capVu0AddVectorXYZ(rot, rot, speed);
        Adjust_theta_vec(rot);
    }
    setLocalRotation(rot);
}

INCLUDE_ASM(stepPos__10espEmitter);

void espEmitter::stepSpeed() {
    cVec speed(m_SpeedX, m_SpeedY, m_SpeedZ);
    cVec pos(m_SpeedPosX, m_SpeedPosY, m_SpeedPosZ);
    if (m_SpeedKeep != 0.0f) {
        sceVu0ScaleVectorXYZ(speed, speed, m_SpeedKeep);
    }
    cVec accel;
    sceVu0Normalize(accel, speed);
    sceVu0ScaleVectorXYZ(accel, accel, m_Accel);
    capVu0AddVectorXYZ(speed, speed, accel);
    speed.y -= m_Gravity;
    pos += speed;
    m_SpeedX = speed.x;
    m_SpeedY = speed.y;
    m_SpeedZ = speed.z;
    m_SpeedPosX = pos.x;
    m_SpeedPosY = pos.y;
    m_SpeedPosX = pos.z; /* a slip of the game: the last one should be z */
}

void espEmitter::leaveParent() {
    if (m_pParts && m_DetachCnt >= 0) {
        m_DetachCnt -= 2;
        if (m_DetachCnt <= 0) {
            m_DetachCnt = 0;
            cVec speed(m_SpeedX, m_SpeedY, m_SpeedZ);
            cMatrix mtx;
            MtxCopy(mtx, m_pObj->m_Mtx);
            MtxSetTrans(mtx, cVec());
            sceVu0ApplyMatrix(speed, mtx, speed);
            m_SpeedX = speed.x;
            m_SpeedY = speed.y;
            m_SpeedZ = speed.z;
            cVec localRot = getLocalRotation();
            cVec rot;
            MtxGetRotVec(rot, getWorldMatrix(), 0);
            setLocalRotation(localRot);
            setWorldRotation(rot);
            setParent(0);
            m_pParts = 0;
        }
    }
}

INCLUDE_ASM(getMakeNum__10espEmitter);

void espEmitter::killOf(cObj *pOwner, int ownerId) {
    if (m_pOwner == pOwner && m_OwnerId == ownerId) {
        kill();
    }
}

int espEmitter::setup() {
    m_EndFrame = m_Param.m_EndFrame;
    return 1;
}

INCLUDE_ASM(init__10espEmitterP8EST_DATAP4cObjT2P12tagEFF_PARAMiii);

void espEmitter02::Move() {
    if (m_Flag & FLAG_STOP) {
        return;
    }
    m_Flag |= FLAG_PLACED;
    m_Flag |= FLAG_SPEED_RATE;
    if (m_ParamFlag & tagEFF_PARAM::FLAG_NO_SPEED_RATE) {
        m_Flag &= ~FLAG_SPEED_RATE;
    }
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_OWN_SPEED) {
        m_Flag &= ~FLAG_SPEED_RATE;
    }
    if (m_pObj && (m_pObj->m_ModelFlag & 0x80000000)) {
        m_DetachCnt = 0;
        kill();
    }
    if (ESP_IS_SCALED) {
        addFrameRate(&m_FrameCnt);
    } else {
        m_FrameCnt += 1.0f;
    }
    if (m_EndFrame && m_FrameCnt >= m_EndFrame) {
        kill();
        return;
    }
    if (m_Timer >= m_StartFrame) {
        m_Radius += m_RadiusSpeed;
        m_RadiusSpeed += m_RadiusAccel;
        m_RadiusSpeed *= m_RadiusKeep;
        stepSpeed();
        leaveParent();
        stepRot();
        stepPos();
        if (m_pParts) {
            cMatrix parts;
            cMatrix mtx;
            MtxCopy(mtx, getWorldMatrix());
            MtxCopy(parts, m_pParts->m_Mtx);
            cVec scale;
            MtxGetScaleVec(scale, parts);
            scale.x = 1.0f / scale.x;
            scale.y = 1.0f / scale.y;
            scale.z = 1.0f / scale.z;
            cMatrix inv;
            MtxInitScaleVec(inv, scale);
            MtxMultiply(parts, parts, inv);
            MtxMultiply(mtx, parts, mtx);
            setWorldMatrix(mtx);
        }
    }
    if (m_Flag & FLAG_END) {
        if (getChildNum() == 0) {
            leave(getParent());
            PushEmitter(this);
        }
        return;
    }
    if (ESP_IS_SCALED) {
        addFrameRate(&m_Timer);
    } else {
        m_Timer += 1.0f;
    }
    int num = getMakeNum();
    cMatrix center;
    MtxCopy(center, getWorldMatrix());
    cVec rot(0.0f, 0.0f, 0.0f);
    f32 step = PI * 2.0f / num;
    if (m_pEst->m_Emitter.m_EndScale != 0.0f && m_LastFrame != m_StartFrame) {
        f32 rate = m_Timer / (m_LastFrame - m_StartFrame);
        m_Scale = (1.0f - rate) + m_pEst->m_Emitter.m_EndScale * rate;
    } else {
        m_Scale = 1.0f;
    }
    cVec trans(0.0f, 0.0f, 0.0f);
    if (m_Axis == AXIS_Z) {
    trans.z = m_Radius;
    } else if (m_Axis == AXIS_X) {
    trans.x = m_Radius;
    } else if (m_Axis == AXIS_Y) {
    trans.y = m_Radius;
    }
    while (num-- > 0) {
        setWorldMatrix(center);
        cMatrix rotMtx;
        cMatrix transMtx;
        cMatrix mtx;
        MtxCopy(mtx, getWorldMatrix());
        MtxInitRotVec(rotMtx, rot, 0);
        MtxInitTransVec(transMtx, trans);
        MtxMultiply(rotMtx, rotMtx, transMtx);
        MtxMultiply(mtx, mtx, rotMtx);
        setWorldMatrix(mtx);
        cMatrix world;
        MtxCopy(world, getWorldMatrix());
        if (m_Axis == AXIS_Z) {
        rot.y += step;
        rot.y = Adjust_theta(rot.y);
        } else if (m_Axis == AXIS_X) {
        rot.z += step;
        rot.z = Adjust_theta(rot.z);
        } else if (m_Axis == AXIS_Y) {
        rot.x += step;
        rot.x = Adjust_theta(rot.x);
        }
        espBase *pEsp = (espBase *)PullEsp((eEspId)m_pEst->m_EspId);
        if (pEsp) {
            f32 scale = m_Param.field_0x40;
            m_Param.field_0x40 *= m_Scale;
            initEsp(pEsp);
            m_Param.field_0x40 = scale;
            if (pEsp->setup(&m_Param) == 0) {
                pEsp->kill();
            }
            int partsNo = m_pEst->m_PartsNo;
            if (pEsp->m_DetachFrame == 0 || partsNo == -1) {
                pEsp->leaveParent();
            } else {
                pEsp->detach();
            }
        }
    }
    setWorldMatrix(center);
}

void espEmitter02::stepRot() {
    cVec rot = getLocalRotation();
    m_RotSpeedX *= m_pEst->m_Emitter.m_RotKeepStart;
    m_RotSpeedY *= m_pEst->m_Emitter.m_RotKeepStart;
    m_RotSpeedZ *= m_pEst->m_Emitter.m_RotKeepStart;
    m_RotSpeedX = Adjust_theta(m_RotSpeedX + m_pEst->m_Emitter.m_RotKeep[0] * 0.001f);
    m_RotSpeedY = Adjust_theta(m_RotSpeedY + m_pEst->m_Emitter.m_RotKeep[1] * 0.001f);
    m_RotSpeedZ = Adjust_theta(m_RotSpeedZ + m_pEst->m_Emitter.m_RotKeep[2] * 0.001f);
    cVec speed(m_RotSpeedX, m_RotSpeedY, m_RotSpeedZ);
    capVu0AddVectorXYZ(rot, rot, speed);
    Adjust_theta_vec(rot);
    setLocalRotation(rot);
}

void espEmitter02::stepPos() {
}

void espEmitter02::stepSpeed() {
    cVec speed(m_SpeedX, m_SpeedY, m_SpeedZ);
    cVec pos;
    pos = getLocalTranslation();
    if (m_SpeedKeep != 0.0f) {
        sceVu0ScaleVectorXYZ(speed, speed, m_SpeedKeep);
    }
    cVec accel;
    sceVu0Normalize(accel, speed);
    sceVu0ScaleVectorXYZ(accel, accel, m_Accel);
    capVu0AddVectorXYZ(speed, speed, accel);
    speed.y -= m_Gravity;
    pos += speed;
    m_SpeedX = speed.x;
    m_SpeedY = speed.y;
    m_SpeedZ = speed.z;
    setLocalTranslation(pos);
}

void espEmitter02::leaveParent() {
    if (m_pParts && m_DetachCnt >= 0) {
        m_DetachCnt -= 2;
        if (m_DetachCnt <= 0) {
            m_DetachCnt = 0;
            cMatrix mtx;
            MtxCopy(mtx, getWorldMatrix());
            if (m_pParts) {
                cMatrix parts;
                MtxCopy(parts, m_pParts->m_Mtx);
                MtxMultiply(mtx, parts, mtx);
                setWorldMatrix(mtx);
            }
            cVec scale = getWorldScale();
            cVec rot;
            MtxGetRotVec(rot, mtx, 0);
            cVec trans = getWorldTranslation();
            setLocalScale(scale);
            setLocalRotation(rot);
            setLocalTranslation(trans);
            cVec speed(m_SpeedX, m_SpeedY, m_SpeedZ);
            MtxSetTrans(mtx, cVec());
            sceVu0ApplyMatrix(speed, mtx, speed);
            m_SpeedX = speed.x;
            m_SpeedY = speed.y;
            m_SpeedZ = speed.z;
            setParent(0);
            m_pParts = 0;
        }
    }
}

int espEmitter02::setup() {
    m_Radius = m_pEst->m_Emitter.m_Radius;
    m_RadiusSpeed = m_pEst->m_Emitter.m_RadiusSpeed;
    m_RadiusAccel = m_pEst->m_Emitter.m_RadiusAccel;
    m_RadiusKeep = 1.0f - m_pEst->m_Emitter.m_RadiusLoss;
    m_Axis = m_pEst->m_Emitter.m_CircleAxis;
    return 1;
}

int espEmitter03::setup() {
    if (m_pObj) {
        m_Rno0 = m_pObj->m_Rno0;
        m_Rno1 = m_pObj->m_Rno1;
        m_Rno2 = m_pObj->m_Rno2;
        m_Rno3 = m_pObj->m_Rno3;
        return espEmitter::setup();
    }
    return 0;
}

void espEmitter03::Move() {
    bool isSame = true;
    if (isRno0(m_pObj, 0) && m_pObj->m_Rno0 != m_Rno0) {
        isSame = false;
    }
    if (isRno0(m_pObj, 1) && m_pObj->m_Rno1 != m_Rno1) {
        isSame = false;
    }
    if (isRno0(m_pObj, 2) && m_pObj->m_Rno2 != m_Rno2) {
        isSame = false;
    }
    if (isRno0(m_pObj, 3) && m_pObj->m_Rno3 != m_Rno3) {
        isSame = false;
    }
    if (!isSame) {
        kill();
    }
    espEmitter::Move();
}
