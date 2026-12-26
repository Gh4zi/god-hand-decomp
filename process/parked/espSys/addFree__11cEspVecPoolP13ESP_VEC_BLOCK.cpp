/* 81.5%, the loop has one jump more */
void cEspVecPool::addFree(ESP_VEC_BLOCK *pBlock) {
    ESP_VEC_BLOCK *p = &m_FreeHead;
    while (p) {
        if (pBlock->m_pVec < p->m_pVec) {
            pBlock->m_pNext = p;
            pBlock->m_pPrev = p->m_pPrev;
            pBlock->m_pPrev->m_pNext = pBlock;
            p->m_pPrev = pBlock;
            break;
        }
        if (p->m_pNext == 0) {
            p->m_pNext = pBlock;
            pBlock->m_pPrev = p;
            pBlock->m_pNext = 0;
            break;
        }
        p = p->m_pNext;
    }
    joinFree();
}
