/* 84%, 5 instructions short. The loop over m_LoadNo: the game also takes the address of Mc, 0x13 ($s3) and 0x11 ($s4) out of the loop,
   ours only 6 and -1. cMcLoad::fileLoad with the same text matches. Excluded: the check of m_Version (not in this one). Next: other forms of the last two tests of m_TopNo. */
void cMcSave::fileLoad() {
    int ret;

    switch (m_SubStep) {
    case 0:
    next:
        for (;;) {
            if (m_LoadNo >= FILE_NUM) {
                setStep(STEP_SAVE_MENU);
                if (Mc.m_TopNo == -1) {
                    m_TopNo = ClockTimeCheck();
                    m_CursorNo = 1;
                } else {
                    m_TopNo = Mc.m_TopNo;
                    m_CursorNo = Mc.m_CursorNo;
                }
                if (m_TopNo == FILE_NUM - 1) {
                    m_TopNo = 0;
                    m_CursorNo = 0;
                    return;
                }
                if (m_TopNo >= FILE_NUM - 2) {
                    m_CursorNo = m_TopNo - (FILE_NUM - 4);
                    m_TopNo = FILE_NUM - 3;
                }
                return;
            }
            if (isFile(m_LoadNo) == true) {
                break;
            }
            m_LoadNo++;
        }
        McPort.SetDirName(m_LoadNo);
        ret = McPort.ReadOpen(McPort.m_DirName, false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = 1;
        break;
    case 1:
        if (McPort.CheckCommand(&ret) == true) {
            switch (ReadOpenCheck(ret)) {
            case CHECK_OK:
                m_Fd = ret;
                ret = McPort.ReadFile(m_Fd, GetInfoDataAddr(m_LoadNo), INFO_SIZE, false);
                if (!ASyncCommandCheck(ret)) {
                    setStep(STEP_ERROR);
                    return;
                }
                m_SubStep = 2;
                break;
            case CHECK_NO_FILE:
                m_IsFile.off(m_LoadNo);
                goto next;
            case CHECK_NO_FORMAT:
                setStep(STEP_SLOT_CHECK);
                break;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    case 2:
        if (McPort.CheckCommand(&ret) == true) {
            switch (ReadFileCheck(ret)) {
            case CHECK_OK:
                ret = McPort.FileClose(m_Fd, false);
                if (!ASyncCommandCheck(ret)) {
                    setStep(STEP_ERROR);
                    return;
                }
                m_SubStep = 3;
                break;
            case CHECK_NO_FORMAT:
                setStep(STEP_SLOT_CHECK);
                break;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    case 3:
        if (McPort.CheckCommand(&ret) == true) {
            switch (ReadFileCloseCheck(ret)) {
            case CHECK_OK:
                m_LoadNo++;
                goto next;
            case CHECK_NO_FORMAT:
                setStep(STEP_SLOT_CHECK);
                break;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    }
}
