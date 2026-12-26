/* 81%: the address of SubScrHeap is loaded before the test of m_pIdData */
void cMcSys::ReleseIdData() {
    if (m_pIdData) {
        m_Id.release();
        IDManager->releaseIDData((eIdData)11);
        if (m_pIdData) {
            SubScrHeap.free(m_pIdData);
        }
        m_pIdData = 0;
        m_Flag &= ~FLAG_DISP;
        m_Flag &= ~FLAG_GAME_MOVE;
    }
}
