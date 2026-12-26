/* two more `daddu` in the original in front of the loop: the zero arguments of link() */
void cMessage::roomInit() {
    getMessage()->m_pData[DATA_ROOM] = (MESS_DATA *)SearchData(Sys.m_pRoomData, "MSD", Sys.m_Language);
    MessScript *mess = m_Mess;
    for (int i = 0; i < MESS_NUM - 1; i++) {
        MessScript *next = mess + 1;
        mess->link(0, next, 0, 0);
        mess = next;
    }
    mess->link(0, 0, 0, 0);
    m_NextId = 1;
    m_pFree = m_Mess;
    m_pTop = 0;
}
