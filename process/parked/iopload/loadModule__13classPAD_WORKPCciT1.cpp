/* main:0x2be240, 95.5%, same length. Two blocks too many: the first bnez behind strrchr goes one instruction farther than in the game,
   where the arm of a failed sceSifAllocIopHeap ends in b; daddu $a0, $s4.
   Excluded: the assignments of pName inside the conditions, a return in place of the break (91.7%, printf moves to the front).
   Next: the shape of the loop (while, exit first) and of the lower case loops (pointer or number). */
#include <new>
#include "Sys.h"
#include "cDvd.h"
#include "cMc.h"
#include "cMovie.h"
#include "cSnd.h"
#include "ctype.h"
#include "libcdvd.h"
#include "libdma.h"
#include "libgraph.h"
#include "memory.h"
#include "pad.h"
#include "sif.h"
#include "sifrpc.h"
#include "stdio.h"
#include "string.h"


int classPAD_WORK::loadModule(const char *name, int argLen, const char *arg) {
    if (m_pIrx) {
        char *pName = strrchr(name, '/');
        if (pName) {
            pName++;
        } else {
            pName = strrchr(name, '\\');
            if (pName) {
                pName++;
            } else {
                pName = (char *)name;
            }
        }
        IRX_FILE::ENTRY *pEntry = m_pIrx->m_Entry;
        for (int i = 0; i < m_pIrx->m_Num; i++, pEntry++) {
            int j;
            for (j = 0; pName[j] && pName[j] != ';'; j++) {
                pName[j] = tolower(pName[j]);
            }
            pName[j] = 0;
            for (j = 0; pEntry->m_Name[j]; j++) {
                pEntry->m_Name[j] = tolower(pEntry->m_Name[j]);
            }
            if (strcmp(pName, pEntry->m_Name) == 0) {
                u8 *pData = (u8 *)m_pIrx + pEntry->m_Offset;
                void *pIop = sceSifAllocIopHeap(pEntry->m_Size);
                if (!pIop) {
                    printf("iopload.cpp : sceSifAllocIopHeap Faild!\n");
                    break;
                }
                sceSifDmaData dma;
                dma.data = (u32)pData;
                dma.addr = (u32)pIop;
                dma.size = pEntry->m_Size;
                dma.mode = 0;
                u32 id = sceSifSetDma(&dma, 1);
                while (sceSifDmaStat(id) < 0) {
                }
                return sceSifLoadModuleBuffer(pIop, argLen, arg);
            }
        }
    }
    return sceSifLoadModule(name, argLen, arg);
}
