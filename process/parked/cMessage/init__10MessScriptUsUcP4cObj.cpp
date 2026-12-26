/* the -1 of m_Page and m_VoiceId is one register: the type of m_Page */
void MessScript::init(u16 no, u8 group, cObj *obj) {
    m_Flag |= FLAG_USED;
    setObj(obj);
    m_Group = group;
    m_pVoiceData = 0;
    field_0x2d = 0;
    m_WaitCount = 0;
    m_Wait = 0;
    m_StartCut = 0;
    m_EndCut = 0;
    m_EndFrame = 0;
    m_Page = -1;
    m_VoiceId = -1;
    setMessage(no);
    m_State = STATE_START;
    m_Step = 0;
    m_StepSub = 0;
    m_StateSub = 0;
}
