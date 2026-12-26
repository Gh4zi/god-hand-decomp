/* 97.7%: in case 1 the store m_Rno3 = 0 is shared with case 6 in the game (b to it, m_BiteNum in the delay slot). Excluded: the order of the four statements of case 1.
   Next: case 6 with fewer stores of its own. */
void cOm5a::R1_bite() {
    switch (m_Rno2) {
    case 0:
        m_JawAng = 0.0f;
        m_BiteTimer = (irand() & 15) + 15;
        m_BiteNum = 0;
        m_Rno2 = 1;
        m_Rno3 = 0;
    case 1:
        if (--m_BiteTimer <= 0) {
            m_BiteTimer = 8;
            m_BiteNum++;
            m_Rno2 = 2;
            m_Rno3 = 0;
        }
        break;
    case 2:
        m_JawAng += 5.0f * (PI / 180.0f);
        if (getParts(PARTS_JAW_LEFT)) {
            getParts(PARTS_JAW_LEFT)->m_Rot.y = -m_JawAng;
        }
        if (getParts(PARTS_JAW_RIGHT)) {
            getParts(PARTS_JAW_RIGHT)->m_Rot.y = m_JawAng;
        }
        m_Rno2 = 3;
        m_Rno3 = 0;
        break;
    case 3:
        m_JawAng -= 5.0f * (PI / 180.0f);
        if (getParts(PARTS_JAW_LEFT)) {
            getParts(PARTS_JAW_LEFT)->m_Rot.y = -m_JawAng;
        }
        if (getParts(PARTS_JAW_RIGHT)) {
            getParts(PARTS_JAW_RIGHT)->m_Rot.y = m_JawAng;
        }
        if (--m_BiteTimer > 0) {
            m_Rno2 = 2;
            m_Rno3 = 0;
        } else {
            m_Rno2 = 4;
            m_Rno3 = 0;
        }
        break;
    case 4:
        m_JawAng += 20.0f * (PI / 180.0f);
        if (getParts(PARTS_JAW_LEFT)) {
            getParts(PARTS_JAW_LEFT)->m_Rot.y = -m_JawAng;
        }
        if (getParts(PARTS_JAW_RIGHT)) {
            getParts(PARTS_JAW_RIGHT)->m_Rot.y = m_JawAng;
        }
        if (m_JawAng >= PI / 2.0f) {
            if (m_pDamageGive) {
                m_pDamageGive->SetDamageCollFlashActive(true, 2);
                Snd.SeCall(SE_BLK_0, 0x111, *this, 0, 0, 0, 0);
            }
            m_Rno2 = 5;
            m_Rno3 = 0;
        }
        break;
    case 5:
        m_JawAng -= 5.0f * (PI / 180.0f);
        if (getParts(PARTS_JAW_LEFT)) {
            getParts(PARTS_JAW_LEFT)->m_Rot.y = -m_JawAng;
        }
        if (getParts(PARTS_JAW_RIGHT)) {
            getParts(PARTS_JAW_RIGHT)->m_Rot.y = m_JawAng;
        }
        if (m_JawAng <= 0.0f) {
            if (getParts(PARTS_JAW_LEFT)) {
                getParts(PARTS_JAW_LEFT)->m_Rot.y = 0.0f;
            }
            if (getParts(PARTS_JAW_RIGHT)) {
                getParts(PARTS_JAW_RIGHT)->m_Rot.y = 0.0f;
            }
            if ((irand() & 1) || m_BiteNum >= 2) {
                m_Rno2 = 6;
                m_Rno3 = 0;
            } else {
                m_JawAng = 0.0f;
                m_BiteTimer = 4;
                m_Rno2 = 1;
                m_Rno3 = 0;
            }
        }
        break;
    case 6:
        m_DamageSum = 0;
        m_Rno1 = R1_WAIT;
        m_Rno2 = 0;
        m_Rno3 = 0;
        break;
    }
}
