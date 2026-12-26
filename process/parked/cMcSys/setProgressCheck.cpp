/* 94.8%, registers only: in front of the first loop the game takes out 1, -1 and &m_IsFile in this order, ours -1, &m_IsFile, 1.
   Excluded: other forms of the test, bit = 1 << no first or the operands swapped in isFile() (breaks GetNewFile, cMcLoad), the place of num. */
void cMcSys::setProgressCheck() {
    if (m_CheckNo + m_LoadNo == 0) {
        return;
    }
    f32 checkRate = 0.5f;
    f32 loadRate = 1.0f;
    f32 sum = m_CheckNo * checkRate;
    for (int i = 0; i < m_CheckNo; i++) {
        if (!isFile(i)) {
            sum += loadRate;
        }
    }
    for (int i = 0; i < m_LoadNo; i++) {
        if (isFile(i) == true) {
            sum += loadRate;
        }
    }
    f32 total = checkRate * 20.0f + loadRate * 20.0f;
    setProgress(sum / total);
}
