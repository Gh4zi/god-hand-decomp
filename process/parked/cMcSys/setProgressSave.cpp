/* 71%: the way out of the second loop (i == 0) has another flow */
void cMcSys::setProgressSave() {
    f32 frames[PROGRESS_NUM] = { 80.0f, 100.0f, 100.0f, 100.0f, 30.0f, 80.0f };
    f32 sum = 0.0f;
    f32 now = 0.0f;
    int i;
    for (i = 0; i < PROGRESS_NUM; i++) {
        sum += frames[i];
    }
    for (i = 0; i < PROGRESS_NUM; i++) {
        if (m_ProgressCnt[i] == 0) {
            break;
        }
        now += frames[i];
    }
    if (i == 0) {
        return;
    }
    if (i != m_ProgressNo) {
        m_ProgressNo = i;
        m_ProgressAdd = (now / sum - m_Progress) / frames[i - 1];
    }
    f32 progress = m_Progress + m_ProgressAdd;
    if (progress > 1.0f) {
        progress = 1.0f;
    }
    setProgress(progress);
}
