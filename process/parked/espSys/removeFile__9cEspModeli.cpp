/* 81.6%, the same cause as addFile */
int cEspModel::removeFile(int type) {
    if (type >= FILE_NUM) {
        return 0;
    }
    EMD_FILE *pFile = m_pFile[type];
    if (pFile == 0) {
        return 0;
    }
    for (int i = 0; i < pFile->m_Num; i++) {
        EMD_MODEL *pModel;
        if (pFile->get(i, &pModel) && pModel) {
            m_pModel[i] = 0;
        }
    }
    m_pFile[type] = 0;
    return 1;
}
