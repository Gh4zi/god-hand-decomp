/* 97%, 2 instructions too many. Only the tree of the switch behind GetInfoCheck: the game has beql 1; blez; slti 5; slti 3, ours tests < 2 in place of blez.
   Excluded: CHECK_ERROR beside default, with a body of its own, with the fall through into default. Next: the switch with an if for one of the results. */
void cMcSave::formatProc() {
    int ret;

    m_Count++;
    switch (m_SubStep) {
    case 0:
        setMess(MESS_FORMAT);
        clearInfo();
        ret = McPort.Format(false);
        if (!ASyncCommandCheck(ret)) {
            setStep(STEP_ERROR);
            return;
        }
        m_SubStep = 1;
    case 1:
        if (McPort.CheckCommand(&ret) == true) {
            if (FormatCheck(ret) == CHECK_OK) {
                ret = McPort.GetInfo(false);
                if (!ASyncCommandCheck(ret)) {
                    setStep(STEP_ERROR);
                    return;
                }
                m_SubStep = 2;
            } else {
                setStep(STEP_ERROR);
            }
        }
        break;
    case 2:
        if (m_Count < 160) {
            return;
        }
        if (McPort.CheckCommand(&ret) == true) {
            setMess(MESS_NONE);
            switch (GetInfoCheck(ret)) {
            case CHECK_OK:
                if (!McPort.m_IsFormat) {
                    setError(ERROR_FORMAT);
                    return;
                }
                setStep(STEP_WRITE_FILE);
                setMess(MESS_SAVE);
                break;
            case CHECK_ERROR:
                setStep(STEP_ERROR);
                break;
            case CHECK_CHANGED:
            case CHECK_NO_FORMAT:
                m_Error = ERROR_FORMAT;
            default:
                setStep(STEP_ERROR);
                break;
            }
        }
        break;
    }
}
