/* 87.5%, five registers */
void cEspVecPool::joinFree() {
    ESP_VEC_BLOCK *p = &m_FreeHead;
    if (p->m_pNext) {
        do {
            ESP_VEC_BLOCK *pNext = p->m_pNext;
            if (p->m_pVec + p->m_Num == pNext->m_pVec) {
                p->m_Num += pNext->m_Num;
                if (pNext->m_pNext) {
                    pNext->m_pNext->m_pPrev = pNext->m_pPrev;
                }
                p->m_pNext = pNext->m_pNext;
                deleteBlock(pNext);
                p = &m_FreeHead;
            }
            p = p->m_pNext;
        } while (p && p->m_pNext);
    }
}
