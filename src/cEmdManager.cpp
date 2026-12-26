#include "cEmdManager.h"

static cDataHolder EmDataHolder[32];
cDataManager g_EmdManager(EmDataHolder, 32);

int getLoadedNum(cDataManager *pManager) {
    int num = 0;
    cDataHolder *pHolder = pManager->m_pHolder;

    for (int i = 0; i < pManager->m_Num; i++) {
        if (pHolder[i].isLoaded() == true) {
            num++;
        }
    }
    return num;
}

int getLoadedId(cDataManager *pManager, u32 no) {
    u32 num = 0;
    cDataHolder *pHolder = pManager->m_pHolder;

    for (int i = 0; i < pManager->m_Num; i++) {
        if (pHolder[i].isLoaded() == true) {
            if (num == no) {
                return pHolder[i].m_Id;
            }
            num++;
        }
    }
    return cDataHolder::ID_NONE;
}
