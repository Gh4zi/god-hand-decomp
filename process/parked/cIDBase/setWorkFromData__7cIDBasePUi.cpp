/* 91%. In the test of the two managers the original loads IDSys, IDManager, then IDSys->pManager; ours reads pManager before IDManager.
   Excluded: the sides exchanged, either side as a local. Next: an inline function for the test. */
int cIDBase::setWorkFromData(u32 *pData) {
    ID_FILE *pFile = (ID_FILE *)pData;
    if (pFile->mark != ID_FILE_MARK) {
        return 0;
    }
    cIDParam *pParam = pFile->param;
    m_WorkNum = 0;
    if (IDSys->pManager == IDManager) {
        for (u32 i = 0; i < pFile->num; i++) {
            if (!(pFile->param[i].m_Flag & cIDWork::FLAG_COMMON)) {
                m_WorkNum++;
            }
        }
    } else {
        m_WorkNum = pFile->num;
    }
    if (m_WorkNum != 0) {
        if (m_pWork == 0) {
            m_pWork = IDSys->pManager->allocWork(m_WorkNum, m_Data, m_No);
        }
        if (m_pWork) {
            initWork(pParam, m_WorkNum);
            setParent();
            return 1;
        }
    }
    return 0;
}
