/* calcStartEnd__6cOmSub, 32%, 116 of 117. The game computes the address of the target before the sum, ours behind it. Next: an inline function that takes the target as a reference. */

void cOmSub::calcStartEnd() {
    if (m_Reverse == 1) {
        m_StartPos = m_BasePos + m_MovePos;
        m_StartAng = m_BaseAng + m_MoveAng;
        m_EndPos = m_BasePos;
        m_EndAng = m_BaseAng;
    } else {
        m_StartPos = m_BasePos;
        m_StartAng = m_BaseAng;
        m_EndPos = m_BasePos + m_MovePos;
        m_EndAng = m_BaseAng + m_MoveAng;
    }
}
