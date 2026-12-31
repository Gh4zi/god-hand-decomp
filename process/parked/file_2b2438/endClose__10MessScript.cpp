/* 94.87% with `if (m_Flag & FLAG_CLOSE)`, 38 of 39 instructions: only `dsrl v0, v0, 6; andi 1` is `andi 0x40` in ours. With flagTest() 40 of 39 (one copy too many).
   Tried: flagTest() with a reference, a value, an int; its result in a bool, u8 or int; `== true`; the old value of m_Flag in a local.
   Next: a FLAG_CLOSE test that is an inline function of MessScript with other users in this file. */
void MessScript::endClose() {
    m_Flag &= ~FLAG_OPEN;
    if (bitTest(m_Flag, 6)) {
        setState(STATE_END);
        return;
    }
    switch (*m_pScript & 0xFF00) {
    case 0x8000:
        setState(STATE_END);
        break;
    case 0x9000:
        setMessage(m_pScript[1]);
        setState(STATE_START);
        break;
    default:
        setState(STATE_START);
        break;
    }
}
