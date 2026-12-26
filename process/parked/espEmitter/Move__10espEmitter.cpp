/* only place() (inline in the header) differs: the original keeps the addresses of `offset`, `trans`, `rot` and `pos` in saved registers ($s0, $s1, $s3, $s4), ours calculates them for each call. Excluded: helpers with a cMatrix & around MtxInitRotVec and MtxInitTransVec, one more inline function around all of it. getMakeNum and init have the same block. */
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

void espEmitter::Move() {
    if (m_Flag & FLAG_STOP) {
        return;
    }
    m_Flag |= FLAG_SPEED_RATE;
    if (m_ParamFlag & tagEFF_PARAM::FLAG_NO_SPEED_RATE) {
        m_Flag &= ~FLAG_SPEED_RATE;
    }
    if (m_pEst->m_Flag2 & EST_DATA::FLAG2_OWN_SPEED) {
        m_Flag &= ~FLAG_SPEED_RATE;
    }
    if (m_pEst->checkFlag2(EST_DATA::FLAG2_END_WITH_STATE2) || m_pEst->checkFlag2(EST_DATA::FLAG2_END_WITH_STATE)) {
        if (m_pObj && m_pObj->m_Rno0 == 2) {
            kill();
        }
    }
    if (m_pObj && (m_pObj->m_ModelFlag & 0x80000000)) {
        m_DetachCnt = 0;
        kill();
    }
    if (m_Timer >= m_StartFrame) {
        step();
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
    if (ESP_IS_SCALED) {
        addFrameRate(&m_FrameCnt);
    } else {
        m_FrameCnt += 1.0f;
    }
    if (m_EndFrame && (s16)m_FrameCnt >= m_EndFrame) {
        kill();
        return;
    }
    int num = getMakeNum();
    while (num-- > 0) {
        espBase *pEsp = (espBase *)PullEsp((eEspId)m_pEst->m_EspId);
        if (pEsp) {
            initEsp(pEsp);
            if (pEsp->setup(&m_Param) == 0) {
                pEsp->kill();
            }
        }
    }
}
