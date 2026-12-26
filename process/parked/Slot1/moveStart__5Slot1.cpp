/* 0x1e0840, 98.23%, order and registers only. The local pointer `reel` in front of the test of the flag brought the stores right (as in Slot2::moveStart, which matches).
   Left: the constants in front of the loop: 8 (PATT_TREASURE) needs $s7 and the address of g_ps2 $fp, ours the other way round. tools/lreg.py: 8 has refs 3 / length 60, g_ps2 3 / 54, 1 3 / 52;
   the game needs the length of g_ps2 above that of 8, so its address must come in front of the 8. Excluded: another order of the three tests, a switch, i < 3, the chain of m_SlipNum turned round.
   Next idea: something that uses g_ps2 earlier in the loop; tools/permute.py was not run. */
#include "Slot1.h"

void Slot1::moveStart() {
    switch (m_SubStep) {
    case 0: {
        int rates[] = {m_Payout[PAYOUT_RATE_777], m_Payout[PAYOUT_RATE_TREASURE], m_Payout[PAYOUT_RATE_BAR], m_Payout[PAYOUT_RATE_OTHER]};
        SlotReelBase::ePattId patts[] = {SlotReelBase::PATT_777,     SlotReelBase::PATT_TREASURE, SlotReelBase::PATT_BAR, SlotReelBase::PATT_BELZE,
                                         SlotReelBase::PATT_SHANNON, SlotReelBase::PATT_ELVIS,    SlotReelBase::PATT_ZAKO};
        if (m_NextPatt == SlotReelBase::PATT_ANY) {
            for (u32 i = 0; i < sizeof(rates) / sizeof(rates[0]); i++) {
                int rate = rates[i];
                if (bitTest(m_Flag, FLAG_CHANCE)) {
                    rate /= 2;
                }
                if (irand() % rate == 0) {
                    if (patts[i] == SlotReelBase::PATT_777 || patts[i] == SlotReelBase::PATT_TREASURE || patts[i] == SlotReelBase::PATT_BAR) {
                        m_NextPatt = patts[i];
                        g_ps2.Pad_act_set(0x03FF0000, (10 << Sys.m_Unknown564) << 16);
                    } else {
                        m_NextPatt = patts[(irand() & 3) + 3];
                    }
                    break;
                }
            }
            switch (m_NextPatt) {
            case SlotReelBase::PATT_777:
                m_Reel[2].m_SlipNum = m_Reel[1].m_SlipNum = m_Reel[0].m_SlipNum = 2;
                displayScrollLayer(m_Layer[LAYER_777], true);
                displayScrollLayer(m_Layer[LAYER_BAR], false);
                displayScrollLayer(m_Layer[LAYER_TREASURE], false);
                break;
            case SlotReelBase::PATT_BAR:
                m_Reel[2].m_SlipNum = m_Reel[1].m_SlipNum = m_Reel[0].m_SlipNum = 2;
                displayScrollLayer(m_Layer[LAYER_BAR], true);
                displayScrollLayer(m_Layer[LAYER_777], false);
                displayScrollLayer(m_Layer[LAYER_TREASURE], false);
                break;
            case SlotReelBase::PATT_TREASURE:
                m_Reel[2].m_SlipNum = m_Reel[1].m_SlipNum = m_Reel[0].m_SlipNum = 2;
                displayScrollLayer(m_Layer[LAYER_TREASURE], true);
                displayScrollLayer(m_Layer[LAYER_777], false);
                displayScrollLayer(m_Layer[LAYER_BAR], false);
                break;
            case SlotReelBase::PATT_ANY:
                break;
            default:
                m_Reel[2].m_SlipNum = m_Reel[1].m_SlipNum = m_Reel[0].m_SlipNum = SlotReelBase::PATT_MAX;
                break;
            }
        }
        m_Stick.setStep(SlotStick::STEP_DOWN);
        m_SubStep++;
    }
    case 1:
        if (bitTest(m_Stick.m_Flag, SlotStick::FLAG_DOWN)) {
            cVec pos;
            m_Reel[0].getPos(pos);
            m_RotSe = Snd.SeCall(SE_BLK_2, 1, pos.v, 0, 0);
            if (bitTest(m_Reel[0].m_Flag, SlotReelBase::FLAG_READY)) {
                m_Reel[0].setStep(SlotReelBase::STEP_START);
            }
            m_Timer = 5;
            m_SubStep++;
        }
        break;
    case 2:
        if (countDown()) {
            SlotReelBase *reel = &m_Reel[1];
            if (bitTest(m_Reel[1].m_Flag, SlotReelBase::FLAG_READY)) {
                reel->setStep(SlotReelBase::STEP_START);
            }
            m_Timer = 5;
            m_SubStep++;
        }
        break;
    case 3:
        if (countDown()) {
            SlotReelBase *reel = &m_Reel[2];
            if (bitTest(m_Reel[2].m_Flag, SlotReelBase::FLAG_READY)) {
                reel->setStep(SlotReelBase::STEP_START);
            }
            m_SubStep++;
        }
        break;
    case 4:
        if (bitTest(m_Reel[0].m_Flag, SlotReelBase::FLAG_ROT) && bitTest(m_Reel[1].m_Flag, SlotReelBase::FLAG_ROT) &&
            bitTest(m_Reel[2].m_Flag, SlotReelBase::FLAG_ROT)) {
            setStep(STEP_ROT);
        }
        break;
    }
}
