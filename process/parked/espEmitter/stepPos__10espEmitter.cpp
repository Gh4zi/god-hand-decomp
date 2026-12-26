/* first version. Open: the original tests m_DetachCnt == 0 with beql, and has one block less. */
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

void espEmitter::stepPos() {
    cVec pos;
    cVec trans;
    cVec tmp;
    f32 rate = getMoveRate();
    if (rate >= m_pEst->m_Emitter.m_TransStart && rate < m_pEst->m_Emitter.m_TransEnd) {
        cVec speed(m_TransSpeedX, m_TransSpeedY, m_TransSpeedZ);
        tmp = cVec(m_pEst->m_Emitter.m_TransAccel[0], m_pEst->m_Emitter.m_TransAccel[1], m_pEst->m_Emitter.m_TransAccel[2]);
        capVu0AddVectorXYZ(speed, speed, tmp);
        m_TransSpeedX = speed.x;
        m_TransSpeedY = speed.y;
        m_TransSpeedZ = speed.z;
    }
    if (rate >= m_pEst->m_Emitter.m_TransKeepStart) {
        m_TransSpeedX *= m_pEst->m_Emitter.m_TransKeep[0];
        m_TransSpeedY *= m_pEst->m_Emitter.m_TransKeep[1];
        m_TransSpeedZ *= m_pEst->m_Emitter.m_TransKeep[2];
    }
    cVec speedPos(m_SpeedPosX, m_SpeedPosY, m_SpeedPosZ);
    cMatrix mtx;
    MtxCopy(mtx, getLocalMatrix());
    MtxSetTrans(mtx, cVec());
    sceVu0MulVector(tmp, cVec(m_TransSpeedX, m_TransSpeedY, m_TransSpeedZ), m_Param.m_Scale);
    sceVu0ApplyMatrix(trans, mtx, tmp);
    if (m_DetachCnt == 0) {
        cVec parts(m_PartsPosX, m_PartsPosY, m_PartsPosZ);
        capVu0AddVectorXYZ(pos, parts, speedPos);
    } else if (m_pParts) {
        cVec parts = m_pParts->getWorldTranslation();
        capVu0AddVectorXYZ(pos, parts, speedPos);
        m_PartsPosX = parts.x;
        m_PartsPosY = parts.y;
        m_PartsPosZ = parts.z;
    }
    capVu0AddVectorXYZ(pos, pos, trans);
    if (rate >= m_pEst->m_Emitter.m_OffsetKeepStart) {
        cVec offset(m_pEst->m_Emitter.m_Offset[0], m_pEst->m_Emitter.m_Offset[1], m_pEst->m_Emitter.m_Offset[2]);
        m_OffsetX *= m_pEst->m_Emitter.m_OffsetKeep[0];
        m_OffsetY *= m_pEst->m_Emitter.m_OffsetKeep[1];
        m_OffsetZ *= m_pEst->m_Emitter.m_OffsetKeep[2];
        cVec sum(m_OffsetX, m_OffsetY, m_OffsetZ);
        capVu0AddVectorXYZ(tmp, offset, sum);
        capVu0AddVectorXYZ(pos, pos, tmp);
    }
    if (rate >= m_pEst->m_Emitter.m_OffsetStart && rate < m_pEst->m_Emitter.m_OffsetEnd) {
        cVec offset(m_pEst->m_Emitter.m_Offset[0], m_pEst->m_Emitter.m_Offset[1], m_pEst->m_Emitter.m_Offset[2]);
        cVec speed(m_pEst->m_Emitter.m_OffsetSpeed[0], m_pEst->m_Emitter.m_OffsetSpeed[1], m_pEst->m_Emitter.m_OffsetSpeed[2]);
        cVec sum(m_OffsetX, m_OffsetY, m_OffsetZ);
        capVu0AddVectorXYZ(sum, sum, speed);
        capVu0AddVectorXYZ(tmp, sum, offset);
        capVu0AddVectorXYZ(pos, pos, tmp);
        m_OffsetX = sum.x;
        m_OffsetY = sum.y;
        m_OffsetZ = sum.z;
    }
    setWorldTranslation(pos);
}
