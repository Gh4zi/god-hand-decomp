/* which `return 0` the first test jumps to */
const u16 *cMessage::getRubyAddr(u16 no) const {
    if (Sys.m_Language != cSys::LANGUAGE_JP) {
        return 0;
    }
    MESS_DATA *data = m_pData[no >> 12];
    int ruby = data->m_Entry[no & 0xFFF].m_Ruby;
    if (ruby == 0) {
        return 0;
    }
    return (const u16 *)((u8 *)data + ruby);
}
