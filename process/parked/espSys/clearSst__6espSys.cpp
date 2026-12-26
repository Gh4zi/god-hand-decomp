/* lengths equal, only the order of the stores differs */
void espSys::clearSst() {
    m_SstUsed = 0;
    m_pSst = 0;
    m_AreaFlag = -1;
    m_pArea = 0;
    m_SstFlag = -1;
}
