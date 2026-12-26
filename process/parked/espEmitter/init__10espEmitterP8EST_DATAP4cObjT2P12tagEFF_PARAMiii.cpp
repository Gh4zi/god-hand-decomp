/* isMirror is `lbu 0x118; dsrl 7` in the original, `lw; dsrl; andi 1` here (bool and int tried), it moves the saved registers of this and pEst; the addresses at the end as in Move__10espEmitter.cpp. */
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

int espEmitter::init(EST_DATA *pEst, cObj *pObj, cObj *pOwner, tagEFF_PARAM *pParam, int dataType, int ownerId, int effId) {
    m_pOwner = pOwner;
    m_OwnerId = ownerId;
    m_EffId = effId;
    m_DataType = dataType;
    m_pObj = pObj;
    if (pParam) {
        m_ParamFlag = pParam->m_Flag & ~tagEFF_PARAM::FLAG_EVENT_OBJ;
    }
    if (pEst->m_RandSeed) {
        m_RandSeed = pEst->m_RandSeed;
    } else {
        m_RandSeed = irand();
    }
    int isMirror = flagTest(m_ParamFlag, 7);
    EST_EMITTER data = pEst->m_Emitter;
    cVec vec(data.m_Dir[0], data.m_Dir[1], data.m_Dir[2]);
    sceVu0Normalize(vec, vec);
    sceVu0ScaleVectorXYZ(vec, vec, data.m_Speed);
    if (isMirror) {
        vec.x = -vec.x;
    }
    m_SpeedX = vec.x;
    m_SpeedY = vec.y;
    m_SpeedZ = vec.z;
    m_SpeedKeep = data.m_SpeedKeep;
    m_Gravity = -data.m_Gravity;
    m_DetachCnt = data.m_DetachFrame * 2;
    if (!isMirror) {
        vec = cVec(data.m_Rot[0], data.m_Rot[1], data.m_Rot[2]);
        setLocalRotation(vec);
        vec = cVec(data.m_RotSpeed[0], data.m_RotSpeed[1], data.m_RotSpeed[2]);
    } else {
        vec = cVec(data.m_Rot[0], -data.m_Rot[1], -data.m_Rot[2]);
        setLocalRotation(vec);
        vec = cVec(data.m_RotSpeed[0], -data.m_RotSpeed[1], -data.m_RotSpeed[2]);
    }
    m_RotSpeedX = vec.x;
    m_RotSpeedY = vec.y;
    m_RotSpeedZ = vec.z;
    vec = cVec(data.m_TransSpeed[0], data.m_TransSpeed[1], data.m_TransSpeed[2]);
    if (isMirror) {
        vec.x = -vec.x;
    }
    m_TransSpeedX = vec.x;
    m_TransSpeedY = vec.y;
    m_TransSpeedZ = vec.z;
    vec = cVec(data.m_TransAccel[0], data.m_TransAccel[1], data.m_TransAccel[2]);
    if (isMirror) {
        vec.x = -vec.x;
    }
    m_TransAccelX = vec.x;
    m_TransAccelY = vec.y;
    m_TransAccelZ = vec.z;
    vec = cVec(data.m_Offset[0], data.m_Offset[1], data.m_Offset[2]);
    if (isMirror) {
        vec.x = -vec.x;
    }
    setLocalTranslation(vec);
    vec = cVec(data.m_OffsetSpeed[0], data.m_OffsetSpeed[1], data.m_OffsetSpeed[2]);
    if (isMirror) {
        vec.x = -vec.x;
    }
    m_OffsetX = vec.x;
    m_OffsetY = vec.y;
    m_OffsetZ = vec.z;
    int partsNo = pEst->m_PartsNo;
    if (pParam) {
        m_Param = *pParam;
        if (pParam->m_PartsNo >= -3) {
            if (pParam->m_PartsNo != -1) {
                partsNo = pParam->m_PartsNo;
            }
        }
    }
    if (partsNo >= -2 && partsNo != -1) {
        if (pObj) {
            if (partsNo >= pObj->getPartsNum()) {
                char name[64];
                getEffTypeString(name, (eEffDataType)m_DataType);
                return 0;
            }
            cParts *pParts = pObj;
            if (partsNo != -2) {
                pParts = pObj->getParts(partsNo);
            }
            if (partsNo != -2 && isMirror && pParts) {
                if (pParts->m_pLinked == 0) {
                    char name[64];
                    getEffTypeString(name, (eEffDataType)m_DataType);
                } else {
                    pParts = pParts->m_pLinked;
                    m_Param.m_PartsNo = pParts - pObj->getParts(0);
                }
            }
            m_pParts = pParts;
        }
    } else if (partsNo == -3) {
        return 0;
    }
    setEst(pEst);
    if (m_pParts == 0) {
        cMatrix mtx;
        MtxCopy(mtx, getWorldMatrix());
        cMatrix offset;
        setRot(offset, m_Param.m_Rot);
        cMatrix trans;
        setTrans(trans, m_Param.m_Trans);
        MtxMultiply(offset, trans, offset);
        MtxMultiply(mtx, mtx, offset);
        cVec rot;
        MtxGetRotVec(rot, mtx, 0);
        setLocalRotation(rot);
        cVec pos;
        MtxGetTrans(pos, mtx);
        setLocalTranslation(pos);
    }
    if (m_pEst->checkFlag2(EST_DATA::FLAG2_END_WITH_STATE2) || m_pEst->checkFlag2(EST_DATA::FLAG2_END_WITH_STATE)) {
        if (m_pObj) {
            m_StartRno0 = m_pObj->m_Rno0;
            m_StartRno1 = m_pObj->m_Rno1;
        }
    }
    return 1;
}
