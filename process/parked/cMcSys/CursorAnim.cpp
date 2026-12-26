/* 48%: the assignment and the test together give the right three calls for each arrow, but the value is not loaded again; the game loads m_Y again behind the store */
void cMcSys::CursorAnim() {
    if (!(m_Flag & FLAG_DISP)) {
        return;
    }
    if ((m_Id.getIDWork(MARK_ARROW_UP)->m_Y = m_Id.getIDWork(MARK_ARROW_UP)->m_Y - 0.5f) < 75.0f) {
        m_Id.getIDWork(MARK_ARROW_UP)->m_Y = 81.0f;
    }
    if ((m_Id.getIDWork(MARK_ARROW_DOWN)->m_Y = m_Id.getIDWork(MARK_ARROW_DOWN)->m_Y + 0.5f) > 342.0f) {
        m_Id.getIDWork(MARK_ARROW_DOWN)->m_Y = 336.0f;
    }
}
