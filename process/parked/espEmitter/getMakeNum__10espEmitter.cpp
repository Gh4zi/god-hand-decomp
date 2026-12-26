/* the block of place(), see Move__10espEmitter.cpp; the rest is not compared in detail. */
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

int espEmitter::getMakeNum() {
    f32 time = fpuTruncate(m_Timer);
    if (time <= m_StartFrame) {
        return 0;
    }
    if (m_LastFrame > 0 && time > m_LastFrame) {
        kill();
        return 0;
    }
    if ((m_pEst->m_Flag & EST_DATA::FLAG_MAKE_RAND) && (irand(&m_RandSeed) & 7) < 4) {
        return 0;
    }
    if (!(m_Flag & FLAG_PLACED)) {
        step();
    }
    if (m_pEst->m_IntervalAdd == 0 && m_pEst->m_Interval == 0) {
        if (ESP_IS_SCALED) {
            addFrameRate(&m_MakeCnt);
            if (m_MakeCnt >= 1.0f) {
                m_MakeCnt = 0.0f;
                return m_pEst->m_MakeNum < 1 ? 0 : m_pEst->m_MakeNum;
            }
            return 0;
        }
        return m_pEst->m_MakeNum < 1 ? 0 : m_pEst->m_MakeNum;
    }
    if (ESP_IS_SCALED) {
        subFrameRate(&m_Interval);
    } else {
        m_Interval -= 1.0f;
    }
    if (m_Interval <= 0.0f) {
        m_Interval = m_pEst->m_Interval;
        if (m_pEst->m_IntervalAdd) {
            m_Interval += (int)(m_Timer / m_LastFrame * m_pEst->m_IntervalAdd);
            if (m_Interval < 0.0f) {
                m_Interval = 0.0f;
            }
        }
        return m_pEst->m_MakeNum < 1 ? 0 : m_pEst->m_MakeNum;
    }
    return 0;
}
