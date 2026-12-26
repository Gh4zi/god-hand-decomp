/* 76%: the call of ck() in the loops */
void cMcSys::setProgressCheck() {
    int num = m_LoadNo;
    if (m_CheckNo + num == 0) {
        return;
    }
    f32 checkRate = 0.5f;
    f32 loadRate = 1.0f;
    f32 sum = m_CheckNo * checkRate;
    int i;
    for (i = 0; i < m_CheckNo; i++) {
        if (!m_IsFile.ck(i)) {
            sum += loadRate;
        }
    }
    for (i = 0; i < num; i++) {
        if (m_IsFile.ck(i) == true) {
            sum += loadRate;
        }
    }
    setProgress(sum / (checkRate * 20.0f + loadRate * 20.0f));
}
