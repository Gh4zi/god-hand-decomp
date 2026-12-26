/* the original asks the list once in front of the loop and tests STATE_END with bnel */
void cMessage::move() {
    if (!(Sys.m_StopFlag[0] & 0x80000)) {
        for (MessScript *mess = m_pTop; mess;) {
            mess->move();
            if (mess->m_State != MessScript::STATE_END) {
                mess = mess->m_pNext;
            } else {
                mess = deleteWork(mess);
            }
        }
    }
}
