/* 93.8%: a second `return 0` is not joined; next: the test with early returns as in EMD_FILE::get */
int cEspModel::addFile(int type, EMD_FILE *pFile) {
    if (pFile->m_Magic == EMD_MAGIC && type < FILE_NUM) {
        if (m_pFile[type]) {
            return 0;
        }
        m_pFile[type] = pFile;
        for (int i = 0; i < pFile->m_Num; i++) {
            EMD_MODEL *pModel;
            if (pFile->get(i, &pModel) && pModel) {
                m_pModel[i] = pModel;
            }
        }
        return 1;
    }
    return 0;
}
