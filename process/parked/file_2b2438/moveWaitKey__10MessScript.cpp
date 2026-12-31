/* 81.4%, 85 of 86 instructions. All right but the address of WaitKeyCount: the game has a copy of it ($a3 of $a1) for the three stores of 0; ours uses one register.
   Tried: the 0 stored once behind the test (88%, but the game stores it in both arms). Next: a reference to the counter, or an inline function that resets it. */
void MessScript::moveWaitKey() {
    switch (m_Step) {
    case 0:
        if (m_Wait != 0) {
            break;
        }
        m_Flag |= FLAG_WAIT_KEY;
        m_WaitCount = 0;
        m_Step++;
    case 1:
        m_WaitCount++;
        WaitKeyCount++;
        if (bitCk(Sys.m_Flag5e4, 4)) {
            break;
        }
        if (m_KeyMode == 1) {
            if (WaitKeyCount < 90) {
                break;
            }
            WaitKeyCount = 0;
        } else {
            if (!(Sys.m_Key.m_On & KeyMask2) && !(Sys.m_Key.m_Push & 0x10000000)) {
                break;
            }
            WaitKeyCount = 0;
        }
        m_Flag &= ~FLAG_WAIT_KEY;
        m_Flag &= ~FLAG_SKIP;
        nextCode(&m_ScriptTime, &m_pScript);
        setState(STATE_TEXT);
        if (bitCk(Sys.m_Flag5e4, 29)) {
            Event.clearCutSync();
        }
        break;
    }
}
