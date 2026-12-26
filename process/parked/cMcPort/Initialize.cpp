/* 82 to 89%: the game tests ret == -101, else ret >= -100 and ret == 0 (movn, then movz); if chains and a switch with two cases tried. Next: a switch with more cases, or an inline function that gives the bool */
void cMcPort::Initialize() {
    bool isEnd = false;
    do {
        switch (sceMcInit()) {
        case 0:
            isEnd = true;
            break;
        case -101:
            isEnd = true;
            break;
        default:
            break;
        }
    } while (!isEnd);
    m_Command = 0;
    m_Sync = -1;
    m_Result = 0;
    m_Type = 0;
    m_Free = 0;
    m_IsFormat = 0;
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        sprintf(m_DirName, "BISLPM-665500GODH000");
    } else if (Sys.m_Language == cSys::LANGUAGE_US) {
        sprintf(m_DirName, "BASLUS-21503GODHD000");
    } else {
        sprintf(m_DirName, "BESLES-00000GODHD000");
    }
}

