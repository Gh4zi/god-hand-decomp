/* main:0x2bb0c8, 65.5%. p gets $s2 and key $s1, the game has p in $s1 and key in $s2; the game does not join the two stores of m_pData.
   Excluded: return 1 in both arms, one return behind if / else, the free place asked first, one or two pointers, both orders of the stores.
   Next: a small setter of Entry (setData), find() of another return type. */
#include "cCollisionUnit.h"

int cCollisionUserData::set(int key, void *p) {
    Entry *pEntry = find(key);
    if (pEntry) {
        pEntry->m_pData = p;
        return 1;
    }
    Entry *pFree = findFree();
    if (!pFree) {
        return 0;
    }
    pFree->m_pData = p;
    pFree->m_Key = key;
    return 1;
}
