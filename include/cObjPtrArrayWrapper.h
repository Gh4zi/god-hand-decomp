/* All objects of the game that move. */
#ifndef COBJPTRARRAYWRAPPER_H
#define COBJPTRARRAYWRAPPER_H

#include "types.h"
#include "string.h"

class cObj;

class cObjPtrArrayWrapper {
public:
    /* GUESS: the names of the type and its members */
    struct LIST {
        int field_0x00;  /* 0x0 */
        cObj **m_pBegin; /* 0x4 */
        cObj **m_pEnd;   /* 0x8 */
        cObj **m_pLimit; /* 0xC the end of its memory */
    };

    cObj **begin() { return m_pList->m_pBegin; }
    cObj **end() { return m_pList->m_pEnd; }
    cObj **insert(cObj **ppPos, cObj *pObj); /* in front of ppPos */
    /* GUESS: the name; from pFirst to in front of pLast */
    static void copy(cObj **pFirst, cObj **pLast, cObj **pTo) { memmove(pTo, pFirst, (pLast - pFirst) * sizeof(cObj *)); }
    void erase(cObj **ppPos) {
        LIST *pList = m_pList;
        if (ppPos + 1 != pList->m_pEnd) {
            copy(ppPos + 1, pList->m_pEnd, ppPos);
        }
        pList->m_pEnd--;
    }

    LIST *m_pList; /* 0x0 */
};

extern cObjPtrArrayWrapper objArray;

#endif
