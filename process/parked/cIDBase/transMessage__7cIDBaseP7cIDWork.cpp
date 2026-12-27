/* MATCH as a function, but flagSet (0x2acc28) as a template stands in front of __static_initialization_and_destruction_0 in the object, in the game behind it.
   Open: what flagSet is in the source: called twice here and once in 0x2b1c80, never inlined, one copy for both files, written at the very end of the file.
   Excluded: a plain template (wrong place), an inline template (it is inlined).
   With it come 0x2acbe8 and 0x2acc50 for nothing: DefaultParam and DefaultWork become static definitions in place of extern (all three match),
   with the names __static_initialization_and_destruction_0$cIDBase and _GLOBAL_$I$src_cIDBase.cpp. Next: an inline function that the compiler refuses to inline. */
/* GUESS: the name; bit: its value, not its number */
template <class T>
void flagSet(T &flag, int bit, bool isOn) {
    if (isOn) {
        flag |= bit;
    } else {
        flag &= ~bit;
    }
}

void cIDBase::transMessage(cIDWork *pWork) {
    eMessDrawFontPosAttr attr = MESS_DRAW_FONT_RIGHT;
    setMessageFont(pWork->m_TexNo);
    switch (pWork->m_Align) {
    case 1:
    case 2:
    case 3:
    case 4:
        attr = MESS_DRAW_FONT_LEFT;
        break;
    case 0:
        attr = MESS_DRAW_FONT_CENTER;
        break;
    }
    if (m_OtType == ID_OT_TYPE_DEFAULT) {
        MessDrawFont.setOt(pWork->m_OtType, ID_OT_NO_DEFAULT);
    } else {
        MessDrawFont.setOt(m_OtType, ID_OT_NO_DEFAULT);
    }
    MessDrawFont.setZ(pWork->m_OtNo);
    MessDrawFont.setScale(pWork->m_DispScaleX, pWork->m_DispScaleY);
    if (Sys.m_Language == cSys::LANGUAGE_JP) {
        MessDrawFont.setSpace(2.0f, -pWork->m_DispScaleY * 26.0f + 8.0f);
    } else {
        MessDrawFont.setSpace(2.0f, -pWork->m_DispScaleY * 26.0f + 8.0f);
    }
    MessDrawFont.setDrawPos(pWork->m_DispX, pWork->m_DispY, attr);
    MessDrawFont.setMessage(pWork->m_MessageNo ? pWork->m_MessageNo : 0x3000);
    if (flagTest(pWork->m_Flag, cIDWork::NO_MESSAGE_LETTER)) {
        flagSet(MessDrawFont.m_Flag, 4, true);
    } else {
        flagSet(MessDrawFont.m_Flag, 4, false);
    }
    if (pWork->m_MessageNo == 0 && pWork->m_Digit != 0) {
        MessDrawFont.setDrawCounter(0, (pWork->m_Digit - 1) * 30);
    }
    MessDrawFont.draw(0, 0);
}
