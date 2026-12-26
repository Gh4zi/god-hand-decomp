/* the sum stays in $v0 in the original, ours in $v1 */
int cMessage::getMessNo(u16 kind, u16 no) {
    u16 messNo = m_pData[DATA_ROOM]->m_RoomTop;
    messNo += no;
    return messNo | (DATA_ROOM << 12);
}
