/* 91.3%, one saved register short. The constant 1 stands in two registers in the game: $s4 for the shifts of isFile(), $s6 for the two m_IsEnd = 1; ours joins them
   in the pass "loop" (tools/loops.py: r144 savings 4). Excluded: else in place of return, one m_IsEnd = 1 for both arms, a local, == true, permute.py 4 minutes. This text matches as it stands with a compiler that does not join constants of two widths (process/leads/compiler.md); a setter with `const u8 &` does not help here; nor the option -mvu0-use-vf0-vf15, isFile() with its new two locals, eight setters or locals for m_IsEnd (31 December). Same family as cMcSave/fileLoad.cpp (what leaves the loop). */
void cMcBoot::fileLoad() {
    int ret;

    switch (m_SubStep) {
    case 0:
    next:
        for (;;) {
            if (m_LoadNo >= FILE_NUM) {
                omakeStatusSet();
                if (isFile(-1)) {
                    bitOn(Sys.m_Flag584, cSys::FLAG584_MC_FILE);
                    if (!m_IsFree) {
                        setError(ERROR_FULL_FILE);
                        return;
                    }
                    m_IsEnd = 1;
                } else {
                    if (!m_IsFree) {
                        setError(ERROR_FULL);
                        return;
                    }
                    m_IsEnd = 1;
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
            switch (McBoot.ReadOpenCheck(ret)) {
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
            switch (McBoot.ReadFileCheck(ret)) {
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
                if (GetInfoDataAddr(m_LoadNo)->m_Version != 0.1f) {
                    m_IsFile.off(m_LoadNo);
                }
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
