/* 78.4%, 291 of 291 instructions, all differences are registers and order in the four places that make the two colours.
   The game reads eight different registers that nobody has set: from/to = a2/a3 (STEP_3), s3/s2 (STEP_2), s5/s4 (STEP_1), a1/t0 (STEP_GO_OUT); so each case has its own pair.
   Excluded: the order b, g, r one by one; the two declarations swapped; one pair for the whole function (56%); a in the chain (70.9%).
   Next idea: the pairs declared at the top of the function (from3, to3, from2 ...), or an inline function that sets a colour from four numbers. */
void r301CannonGameId::ExecCountDownAnim() {
    if (!bitTest(m_Flag, BIT_COUNT_DOWN)) {
        return;
    }
    switch (m_Step) {
    case STEP_3: {
        COL from;
        COL to;
        from.r = from.g = from.b = 0x80;
        from.a = 0x80;
        to.r = to.g = to.b = 0x80;
        to.a = 0;
        m_Work[ID_3].SetColorAnimNormal(from, to, 20);
        m_Work[ID_3].SetScaleAnimNormal(6.0f, 1.5f, 15);
        m_Work[ID_3].SetDisp(true);
        m_Timer = 30;
        m_Step++;
        break;
    }
    case STEP_2:
        if (m_Timer == 0) {
            m_Work[ID_3].SetDisp(false);
            COL from;
            COL to;
            from.r = from.g = from.b = 0x80;
            from.a = 0x80;
            to.r = to.g = to.b = 0x80;
            to.a = 0;
            m_Work[ID_2].SetColorAnimNormal(from, to, 20);
            m_Work[ID_2].SetScaleAnimNormal(6.0f, 1.5f, 15);
            m_Work[ID_2].SetDisp(true);
            m_Timer = 30;
            m_Step++;
        } else {
            if (m_Timer == 15) {
                Snd.SeCall(SE_BLK_2, 0xB0, pCamWork->m_Pos, 0, 0);
            }
            m_Timer--;
        }
        break;
    case STEP_1:
        if (m_Timer == 0) {
            m_Work[ID_2].SetDisp(false);
            COL from;
            COL to;
            from.r = from.g = from.b = 0x80;
            from.a = 0x80;
            to.r = to.g = to.b = 0x80;
            to.a = 0;
            m_Work[ID_1].SetColorAnimNormal(from, to, 20);
            m_Work[ID_1].SetScaleAnimNormal(6.0f, 1.5f, 15);
            m_Work[ID_1].SetDisp(true);
            m_Timer = 30;
            m_Step++;
        } else {
            if (m_Timer == 15) {
                Snd.SeCall(SE_BLK_2, 0xB0, pCamWork->m_Pos, 0, 0);
            }
            m_Timer--;
        }
        break;
    case STEP_GO:
        if (m_Timer == 0) {
            m_Work[ID_1].SetDisp(false);
            m_Work[ID_GO].SetDisp(true);
            m_Timer = 30;
            m_Step++;
        } else {
            if (m_Timer == 15) {
                Snd.SeCall(SE_BLK_2, 0xB0, pCamWork->m_Pos, 0, 0);
            }
            m_Timer--;
        }
        break;
    case STEP_GO_OUT:
        if (m_Timer == 0) {
            COL from;
            COL to;
            from.r = from.g = from.b = 0x80;
            from.a = 0x80;
            to.r = to.g = to.b = 0x80;
            to.a = 0;
            m_Work[ID_GO].SetColorAnimNormal(from, to, 10);
            m_Timer = 10;
            m_Step++;
        } else {
            if (m_Timer == 20) {
                Snd.SeCall(SE_BLK_2, 0xB1, pCamWork->m_Pos, 0, 0);
            }
            m_Timer--;
        }
        break;
    case STEP_LAST:
        if (m_Timer == 0) {
            m_Work[ID_GO].SetDisp(false);
            bitOff(m_Flag, BIT_COUNT_DOWN);
            m_Step++;
        } else {
            m_Timer--;
        }
        break;
    case STEP_END:
        break;
    }
}
