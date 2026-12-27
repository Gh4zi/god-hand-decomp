/* 0x2afc08, 75%, 16 of 16 instructions, only the order: the game subtracts the time after the loads of m_X and m_Y and in front of the loads of the
   three pointers; ours last. Excluded: a local for the time, the time in front of or behind x and y in the parameters.
   Next idea: another order of the pointers, the ruby or the text among the last parameters, after 0x2afc48 is written (its signature is a guess). */
const u16 *cMessDrawFont::drawLetter(MESS_FONT_ENV *env) {
    int time = m_To - m_Time;
    return drawLetter(m_pText, m_pCode, m_pRubyCode, env, time, m_X, m_Y);
}
