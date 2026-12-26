/* the original has a likely branch and a second end */
void cMessage::closeMessNo(u16 no) {
    MessScript *mess = searchMessNo(no);
    if (mess != 0) {
        mess->startClose();
        return;
    }
}
