/* Everything but the constants: the game takes 1, 2, 3, `id < 2` and 0x80000000 out of the loop, ours stay in it. tools/loops.py: each lives for 1 instruction, so the
   loop may have at most about 52 instructions in the second run (T = 64, minus 3 for each one moved); this text has 67, with a pointer that is counted up beside i 64.
   Excluded: the switch in an inline function (76), `return` in each case, `m_Id` with the number of the case, do / while around the switch (a label too many).
   Next: what makes the loop shorter for the compiler by about 10 instructions, or makes the constants live longer. */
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
        break;
    case 1:
        pEmitter = createEmitter<espEmitter01>(pBuf);
        break;
    case 2:
        pEmitter = createEmitter<espEmitter02>(pBuf);
        break;
    case 3:
        pEmitter = createEmitter<espEmitter03>(pBuf);
        break;
    default:
        pEmitter = createEmitter<espEmitter>(pBuf);
        break;
    }
    pEmitter->m_Id = id;
    return pEmitter;
}

espEmitter *PullEmitter(u8 id) {
    for (int i = 0; i < EMITTER_NUM; i++) {
        if (!bitCkTop(g_EmitterUsed, i)) {
            bitOnTop(g_EmitterUsed, i);
            bitOffTop(g_EmitterKill, i);
            bitOffTop(g_EmitterKillOld, i);
            memset(&g_EmitterBuf[i], 0, sizeof(EMITTER_BUF));
            espEmitter *pEmitter;
            switch (id) {
            case 0:
                pEmitter = createEmitter<espEmitter>(&g_EmitterBuf[i]);
                break;
            case 1:
                pEmitter = createEmitter<espEmitter01>(&g_EmitterBuf[i]);
                break;
            case 2:
                pEmitter = createEmitter<espEmitter02>(&g_EmitterBuf[i]);
                break;
            case 3:
                pEmitter = createEmitter<espEmitter03>(&g_EmitterBuf[i]);
                break;
            default:
                pEmitter = createEmitter<espEmitter>(&g_EmitterBuf[i]);
                break;
            }
            pEmitter->m_Id = id;
            return pEmitter;
        }
    }
    return 0;
}
