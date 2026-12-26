/* 0x1e0ca8, 71.8%, 4132 bytes, all of the logic is there. Found: `reel` in front of the test of the flag, the three stores as statements in the order [0], [1], [2], and
   isPrizePatt and isSamePatt with `const SlotReelBase::ePattId &` as parameters (isChance and isChanceEnd stay by value). Slot2::moveRot matches with all five cases written out, although some are alike.
   Left: each picture is loaded into $v0, copied (`daddu $a0, $v0`) and only then compared: `xori $v0, $v0, 6` with the first register, `^ 7` and all others with the copy. Ours does that for the first
   picture (0x254) only, because there the global common subexpression pass puts a second load at the end of the block; for the others it takes the register of the first load.
   So the comparison with 6 and that with 7 must be loads that the first pass does not join (a label between them?). The other blocks (branches at the end of the arms) follow from it.
   Excluded: methods of the reel with the number of the line, isPrizePatt inside of isSamePatt, `if` with `return` in isPrizePatt or isSamePatt (folded to a range or the results are kept), 700 forms of isChance / isPrizePatt
   for a single picture. Next idea: another type of the parameter or of the result in isSamePatt. */
#include "Slot1.h"

void Slot1::moveRot() {
    switch (m_SubStep) {
    case 0:
        bitOff(m_Flag, FLAG_STOP_L);
        bitOff(m_Flag, FLAG_STOP_S);
        bitOff(m_Flag, FLAG_STOP_R);
        setButton(0, true, true);
        setButton(1, true, true);
        setButton(2, true, true);
        m_SubStep++;
    case 1:
        if ((Sys.m_Key.m_Push & KEY_SLOT_STOP_L) && bitTest(m_Reel[0].m_Flag, SlotReelBase::FLAG_ROT)) {
            if (!bitTest(m_Flag, FLAG_STOP_S) && !bitTest(m_Flag, FLAG_STOP_R)) {
                switch (irand() % 3) {
                case 0:
                default:
                    m_Reel[0].m_StopPatt[0] = m_NextPatt;
                    break;
                case 1:
                    m_Reel[0].m_StopPatt[2] = m_Reel[0].m_StopPatt[0] = m_NextPatt;
                    break;
                case 2:
                    m_Reel[0].m_StopPatt[0] = m_NextPatt;
                    m_Reel[0].m_StopPatt[1] = m_NextPatt;
                    m_Reel[0].m_StopPatt[2] = m_NextPatt;
                    break;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_S) && !bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_Reel[1].m_ResultPatt[0] == m_NextPatt) {
                    m_Reel[0].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[1].m_ResultPatt[1] == m_NextPatt) {
                    m_Reel[0].m_StopPatt[0] = m_NextPatt;
                    m_Reel[0].m_StopPatt[1] = m_NextPatt;
                    m_Reel[0].m_StopPatt[2] = m_NextPatt;
                } else if (m_Reel[1].m_ResultPatt[2] == m_NextPatt) {
                    m_Reel[0].m_StopPatt[2] = m_NextPatt;
                }
            } else if (!bitTest(m_Flag, FLAG_STOP_S) && bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_Reel[2].m_ResultPatt[0] == m_NextPatt) {
                    m_Reel[0].m_StopPatt[2] = m_Reel[0].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[2].m_ResultPatt[1] == m_NextPatt) {
                    m_Reel[0].m_StopPatt[1] = m_NextPatt;
                } else if (m_Reel[2].m_ResultPatt[2] == m_NextPatt) {
                    m_Reel[0].m_StopPatt[2] = m_Reel[0].m_StopPatt[0] = m_NextPatt;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_S) && bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_NextPatt == SlotReelBase::PATT_ANY) {
                    if (isSamePatt(m_Reel[1].m_ResultPatt[0], m_Reel[2].m_ResultPatt[0])) {
                        m_Reel[0].m_NgPatt[0][0] = m_Reel[1].m_ResultPatt[0];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[1], m_Reel[2].m_ResultPatt[2])) {
                        m_Reel[0].m_NgPatt[0][1] = m_Reel[1].m_ResultPatt[1];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[1], m_Reel[2].m_ResultPatt[1])) {
                        m_Reel[0].m_NgPatt[1][0] = m_Reel[1].m_ResultPatt[1];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[2], m_Reel[2].m_ResultPatt[2])) {
                        m_Reel[0].m_NgPatt[2][0] = m_Reel[1].m_ResultPatt[2];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[1], m_Reel[2].m_ResultPatt[0])) {
                        m_Reel[0].m_NgPatt[2][1] = m_Reel[1].m_ResultPatt[1];
                    }
                } else {
                    if (m_Reel[1].m_ResultPatt[0] == m_NextPatt && m_Reel[2].m_ResultPatt[0] == m_NextPatt) {
                        m_Reel[0].m_StopPatt[0] = m_NextPatt;
                    } else if (m_Reel[1].m_ResultPatt[1] == m_NextPatt) {
                        if (m_Reel[2].m_ResultPatt[0] == m_NextPatt) {
                            m_Reel[0].m_StopPatt[2] = m_NextPatt;
                        } else if (m_Reel[2].m_ResultPatt[1] == m_NextPatt) {
                            m_Reel[0].m_StopPatt[1] = m_NextPatt;
                        } else if (m_Reel[2].m_ResultPatt[2] == m_NextPatt) {
                            m_Reel[0].m_StopPatt[0] = m_NextPatt;
                        } else {
                            if (isPrizePatt(m_Reel[1].m_ResultPatt[0])) {
                                m_Reel[0].m_NgPatt[0][0] = m_Reel[1].m_ResultPatt[0];
                            }
                            if (isPrizePatt(m_Reel[1].m_ResultPatt[2])) {
                                m_Reel[0].m_NgPatt[2][0] = m_Reel[1].m_ResultPatt[2];
                            }
                        }
                    } else if (m_Reel[1].m_ResultPatt[2] == m_NextPatt && m_Reel[2].m_ResultPatt[2] == m_NextPatt) {
                        m_Reel[0].m_StopPatt[2] = m_NextPatt;
                    } else {
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[0])) {
                            m_Reel[0].m_NgPatt[0][0] = m_Reel[1].m_ResultPatt[0];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[1])) {
                            m_Reel[0].m_NgPatt[0][1] = m_Reel[1].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[1])) {
                            m_Reel[0].m_NgPatt[1][0] = m_Reel[1].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[1])) {
                            m_Reel[0].m_NgPatt[2][0] = m_Reel[1].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[2])) {
                            m_Reel[0].m_NgPatt[2][1] = m_Reel[1].m_ResultPatt[2];
                        }
                    }
                }
            }
            SlotReelBase *reel = &m_Reel[0];
            if (bitTest(m_Reel[0].m_Flag, SlotReelBase::FLAG_ROT)) {
                reel->setStep(SlotReelBase::STEP_STOP);
            }
            setButton(0, true, false);
            Snd.SeCall(SE_BLK_0, 0x15E, -1, -1, 0, 0);
            bitOn(m_Flag, FLAG_STOP_L);
        } else if ((Sys.m_Key.m_Push & KEY_SLOT_STOP_S) && bitTest(m_Reel[1].m_Flag, SlotReelBase::FLAG_ROT)) {
            if (!bitTest(m_Flag, FLAG_STOP_L) && !bitTest(m_Flag, FLAG_STOP_R)) {
                switch (irand() % 3) {
                case 0:
                default:
                    m_Reel[1].m_StopPatt[0] = m_NextPatt;
                    break;
                case 1:
                    m_Reel[1].m_StopPatt[2] = m_Reel[1].m_StopPatt[0] = m_NextPatt;
                    break;
                case 2:
                    m_Reel[1].m_StopPatt[0] = m_NextPatt;
                    m_Reel[1].m_StopPatt[1] = m_NextPatt;
                    m_Reel[1].m_StopPatt[2] = m_NextPatt;
                    break;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_L) && !bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_Reel[0].m_ResultPatt[0] == m_NextPatt) {
                    m_Reel[1].m_StopPatt[1] = m_Reel[1].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[0].m_ResultPatt[1] == m_NextPatt) {
                    m_Reel[1].m_StopPatt[1] = m_NextPatt;
                } else if (m_Reel[0].m_ResultPatt[2] == m_NextPatt) {
                    m_Reel[1].m_StopPatt[2] = m_Reel[1].m_StopPatt[1] = m_NextPatt;
                }
            } else if (!bitTest(m_Flag, FLAG_STOP_L) && bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_Reel[2].m_ResultPatt[0] == m_NextPatt) {
                    m_Reel[1].m_StopPatt[1] = m_Reel[1].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[2].m_ResultPatt[1] == m_NextPatt) {
                    m_Reel[1].m_StopPatt[1] = m_NextPatt;
                } else if (m_Reel[2].m_ResultPatt[2] == m_NextPatt) {
                    m_Reel[1].m_StopPatt[2] = m_Reel[1].m_StopPatt[1] = m_NextPatt;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_L) && bitTest(m_Flag, FLAG_STOP_R)) {
                if (m_NextPatt == SlotReelBase::PATT_ANY) {
                    if (isSamePatt(m_Reel[0].m_ResultPatt[0], m_Reel[2].m_ResultPatt[0])) {
                        m_Reel[1].m_NgPatt[0][0] = m_Reel[0].m_ResultPatt[0];
                    }
                    if (isSamePatt(m_Reel[0].m_ResultPatt[0], m_Reel[2].m_ResultPatt[2])) {
                        m_Reel[1].m_NgPatt[1][0] = m_Reel[0].m_ResultPatt[0];
                    }
                    if (isSamePatt(m_Reel[0].m_ResultPatt[1], m_Reel[2].m_ResultPatt[1])) {
                        m_Reel[1].m_NgPatt[1][1] = m_Reel[0].m_ResultPatt[1];
                    }
                    if (isSamePatt(m_Reel[0].m_ResultPatt[2], m_Reel[2].m_ResultPatt[0])) {
                        m_Reel[1].m_NgPatt[1][2] = m_Reel[0].m_ResultPatt[2];
                    }
                    if (isSamePatt(m_Reel[0].m_ResultPatt[2], m_Reel[2].m_ResultPatt[2])) {
                        m_Reel[1].m_NgPatt[2][0] = m_Reel[0].m_ResultPatt[2];
                    }
                } else {
                    if (m_Reel[0].m_ResultPatt[0] == m_NextPatt) {
                        if (m_Reel[2].m_ResultPatt[0] == m_NextPatt) {
                            m_Reel[1].m_StopPatt[0] = m_NextPatt;
                        } else if (m_Reel[2].m_ResultPatt[2] == m_NextPatt) {
                            m_Reel[1].m_StopPatt[1] = m_NextPatt;
                        }
                    } else if (m_Reel[0].m_ResultPatt[1] == m_NextPatt && m_Reel[2].m_ResultPatt[1] == m_NextPatt) {
                        m_Reel[1].m_StopPatt[1] = m_NextPatt;
                    } else if (m_Reel[0].m_ResultPatt[2] == m_NextPatt) {
                        if (m_Reel[2].m_ResultPatt[0] == m_NextPatt) {
                            m_Reel[1].m_StopPatt[1] = m_NextPatt;
                        } else if (m_Reel[2].m_ResultPatt[2] == m_NextPatt) {
                            m_Reel[1].m_StopPatt[2] = m_NextPatt;
                        }
                    } else {
                        if (isPrizePatt(m_Reel[0].m_ResultPatt[0])) {
                            m_Reel[1].m_NgPatt[0][0] = m_Reel[0].m_ResultPatt[0];
                        }
                        if (isPrizePatt(m_Reel[0].m_ResultPatt[0])) {
                            m_Reel[1].m_NgPatt[1][0] = m_Reel[0].m_ResultPatt[0];
                        }
                        if (isPrizePatt(m_Reel[0].m_ResultPatt[1])) {
                            m_Reel[1].m_NgPatt[1][1] = m_Reel[0].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[0].m_ResultPatt[2])) {
                            m_Reel[1].m_NgPatt[1][2] = m_Reel[0].m_ResultPatt[2];
                        }
                        if (isPrizePatt(m_Reel[0].m_ResultPatt[2])) {
                            m_Reel[1].m_NgPatt[2][0] = m_Reel[0].m_ResultPatt[2];
                        }
                    }
                }
            }
            SlotReelBase *reel = &m_Reel[1];
            if (bitTest(m_Reel[1].m_Flag, SlotReelBase::FLAG_ROT)) {
                reel->setStep(SlotReelBase::STEP_STOP);
            }
            setButton(1, true, false);
            Snd.SeCall(SE_BLK_0, 0x15E, -1, -1, 0, 0);
            bitOn(m_Flag, FLAG_STOP_S);
        } else if ((Sys.m_Key.m_Push & KEY_SLOT_STOP_R) && bitTest(m_Reel[2].m_Flag, SlotReelBase::FLAG_ROT)) {
            if (!bitTest(m_Flag, FLAG_STOP_L) && !bitTest(m_Flag, FLAG_STOP_S)) {
                switch (irand() % 3) {
                case 0:
                default:
                    m_Reel[2].m_StopPatt[0] = m_NextPatt;
                    break;
                case 1:
                    m_Reel[2].m_StopPatt[2] = m_Reel[2].m_StopPatt[0] = m_NextPatt;
                    break;
                case 2:
                    m_Reel[2].m_StopPatt[0] = m_NextPatt;
                    m_Reel[2].m_StopPatt[1] = m_NextPatt;
                    m_Reel[2].m_StopPatt[2] = m_NextPatt;
                    break;
                }
            } else if (!bitTest(m_Flag, FLAG_STOP_L) && bitTest(m_Flag, FLAG_STOP_S)) {
                if (m_Reel[1].m_ResultPatt[0] == m_NextPatt) {
                    m_Reel[2].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[1].m_ResultPatt[1] == m_NextPatt) {
                    m_Reel[2].m_StopPatt[0] = m_NextPatt;
                    m_Reel[2].m_StopPatt[1] = m_NextPatt;
                    m_Reel[2].m_StopPatt[2] = m_NextPatt;
                } else if (m_Reel[1].m_ResultPatt[2] == m_NextPatt) {
                    m_Reel[2].m_StopPatt[2] = m_NextPatt;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_L) && !bitTest(m_Flag, FLAG_STOP_S)) {
                if (m_Reel[0].m_ResultPatt[0] == m_NextPatt) {
                    m_Reel[2].m_StopPatt[2] = m_Reel[2].m_StopPatt[0] = m_NextPatt;
                } else if (m_Reel[0].m_ResultPatt[1] == m_NextPatt) {
                    m_Reel[2].m_StopPatt[0] = m_NextPatt;
                    m_Reel[2].m_StopPatt[1] = m_NextPatt;
                    m_Reel[2].m_StopPatt[2] = m_NextPatt;
                } else if (m_Reel[0].m_ResultPatt[2] == m_NextPatt) {
                    m_Reel[2].m_StopPatt[2] = m_Reel[2].m_StopPatt[0] = m_NextPatt;
                }
            } else if (bitTest(m_Flag, FLAG_STOP_L) && bitTest(m_Flag, FLAG_STOP_S)) {
                if (m_NextPatt == SlotReelBase::PATT_ANY) {
                    if (isSamePatt(m_Reel[1].m_ResultPatt[0], m_Reel[0].m_ResultPatt[0])) {
                        m_Reel[2].m_NgPatt[0][0] = m_Reel[1].m_ResultPatt[0];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[1], m_Reel[0].m_ResultPatt[2])) {
                        m_Reel[2].m_NgPatt[0][1] = m_Reel[1].m_ResultPatt[1];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[1], m_Reel[0].m_ResultPatt[1])) {
                        m_Reel[2].m_NgPatt[1][0] = m_Reel[1].m_ResultPatt[1];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[2], m_Reel[0].m_ResultPatt[2])) {
                        m_Reel[2].m_NgPatt[2][0] = m_Reel[1].m_ResultPatt[2];
                    }
                    if (isSamePatt(m_Reel[1].m_ResultPatt[1], m_Reel[0].m_ResultPatt[0])) {
                        m_Reel[2].m_NgPatt[2][1] = m_Reel[1].m_ResultPatt[1];
                    }
                } else {
                    if (m_Reel[1].m_ResultPatt[0] == m_NextPatt && m_Reel[0].m_ResultPatt[0] == m_NextPatt) {
                        m_Reel[2].m_StopPatt[0] = m_NextPatt;
                    } else if (m_Reel[1].m_ResultPatt[1] == m_NextPatt) {
                        if (m_Reel[0].m_ResultPatt[0] == m_NextPatt) {
                            m_Reel[2].m_StopPatt[2] = m_NextPatt;
                        } else if (m_Reel[0].m_ResultPatt[1] == m_NextPatt) {
                            m_Reel[2].m_StopPatt[1] = m_NextPatt;
                        } else if (m_Reel[0].m_ResultPatt[2] == m_NextPatt) {
                            m_Reel[2].m_StopPatt[0] = m_NextPatt;
                        } else {
                            if (isPrizePatt(m_Reel[1].m_ResultPatt[0])) {
                                m_Reel[2].m_NgPatt[0][0] = m_Reel[1].m_ResultPatt[0];
                            }
                            if (isPrizePatt(m_Reel[1].m_ResultPatt[2])) {
                                m_Reel[2].m_NgPatt[2][0] = m_Reel[1].m_ResultPatt[2];
                            }
                        }
                    } else if (m_Reel[1].m_ResultPatt[2] == m_NextPatt && m_Reel[0].m_ResultPatt[2] == m_NextPatt) {
                        m_Reel[2].m_StopPatt[2] = m_NextPatt;
                    } else {
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[0])) {
                            m_Reel[2].m_NgPatt[0][0] = m_Reel[1].m_ResultPatt[0];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[1])) {
                            m_Reel[2].m_NgPatt[0][1] = m_Reel[1].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[1])) {
                            m_Reel[2].m_NgPatt[1][0] = m_Reel[1].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[1])) {
                            m_Reel[2].m_NgPatt[2][0] = m_Reel[1].m_ResultPatt[1];
                        }
                        if (isPrizePatt(m_Reel[1].m_ResultPatt[2])) {
                            m_Reel[2].m_NgPatt[2][1] = m_Reel[1].m_ResultPatt[2];
                        }
                    }
                }
            }
            SlotReelBase *reel = &m_Reel[2];
            if (bitTest(m_Reel[2].m_Flag, SlotReelBase::FLAG_ROT)) {
                reel->setStep(SlotReelBase::STEP_STOP);
            }
            setButton(2, true, false);
            Snd.SeCall(SE_BLK_0, 0x15E, -1, -1, 0, 0);
            bitOn(m_Flag, FLAG_STOP_R);
        }
        if (bitTest(m_Reel[0].m_Flag, SlotReelBase::FLAG_STOP) && bitTest(m_Reel[1].m_Flag, SlotReelBase::FLAG_STOP) &&
            bitTest(m_Reel[2].m_Flag, SlotReelBase::FLAG_STOP)) {
            Snd.SeStop((eSndId)m_RotSe);
            m_SubStep++;
        }
        break;
    case 2:
        setStep(STEP_PRIZE);
        break;
    }
}
