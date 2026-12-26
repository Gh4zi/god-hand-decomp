/* the address of g_EmitterBuf stays in the loop (mtlo; madd) and FLAG_END is in a saved register; ours has it the other way round. Next: when pEmitter is set, the form of the test of FLAG_END. */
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

void MoveEmitter() {
    int count = 0;
    bool isStop = bitCkTop(Sys.m_Flag5e4, 15);
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (bitCkTop(g_EmitterUsed, i)) {
            espEmitter *pEmitter = getEmitter(i);
            if (bitCkTop(g_EmitterKillOld, i)) {
                pEmitter->~espEmitter();
                bitOffTop(g_EmitterUsed, i);
            } else if (bitCkTop(g_EmitterKill, i)) {
                bitOnTop(g_EmitterKillOld, i);
            } else {
                if (!(pEmitter->m_Flag & espEmitter::FLAG_END)) {
                    if (pEmitter->m_pObj && (pEmitter->m_pObj->m_ModelFlag & cObj::MODEL_SUSPEND)) {
                        continue;
                    }
                    bool isObjMoving = false;
                    if (pEmitter->m_pObj) {
                        isObjMoving = isFlagClear(pEmitter->m_pObj->m_ModelFlag, cObj::MODEL_SUSPEND);
                    }
                    if (isStop && !(pEmitter->m_ParamFlag & tagEFF_PARAM::FLAG_EVENT)) {
                        if (!getBit(pEmitter->m_ParamFlag, 6)) {
                            if (!isObjMoving) {
                                continue;
                            }
                        } else if (!bitCkTop(Sys.m_Flag5e4, 5)) {
                            continue;
                        }
                    }
                }
                count++;
                pEmitter->Move();
            }
        }
    }
    printf(100, 100, 0, 4, "emitter %d", count);
    g_iEmitterNum[0] = count;
}
