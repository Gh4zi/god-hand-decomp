/* 90.30%, 595 of 598 instructions. Cases 1 to 8 match; what is left are the four loops of case 0.
 * Dealer loops: the game computes `this + 0x17E8` in front of the loop (also the start of the argument of DrawCard) and uses it in the arm with Close,
 * but computes it anew behind the if ($a0 = this + 0x17E8 + 4 * i, kept for both loads). `m_pDealerCard[i]` in the arm and behind it (66%) joins both;
 * `(*(m_pDealerCard + i))` in the arm gives the first half, the second still comes out as another sum.
 * Player loops: 0.001f is loaded in front of 1.0f, which `f32 z = i * 0.001f;` in front of the vector gives.
 * Tried without success: a pointer or reference to the place in the hand, a pointer to the hand, the arms with [0] or [i], z in front of m_ModelFlag.
 * Next idea: one inline function that puts a card at its place (card, i, place of the hand). */
void BlackJack::StepDealCard() {
    switch (m_SubStep) {
    case 0:
        for (int i = 0; i < HAND_NUM; i++) {
            if (m_TestPlayerCard[i] != TEST_CARD_NONE) {
                DrawCard(&m_pPlayerCard[i], m_TestPlayerCard[i]);
                m_pPlayerCard[i]->Open(false);
                m_pPlayerCard[i]->m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
                f32 z = i * 0.001f;
                cVec pos(1.0f, PlayerCardPos[i].y, PlayerCardPos[i].z + z);
                m_pPlayerCard[i]->m_pObj->setPos(pos);
            }
        }
        for (int i = 0; i < HAND_NUM; i++) {
            if (m_TestPlayerCard[i] == TEST_CARD_NONE) {
                DrawCard(&m_pPlayerCard[i], CARD_RANDOM);
                m_pPlayerCard[i]->Open(false);
                m_pPlayerCard[i]->m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
                f32 z = i * 0.001f;
                cVec pos(1.0f, PlayerCardPos[i].y, PlayerCardPos[i].z + z);
                m_pPlayerCard[i]->m_pObj->setPos(pos);
            }
        }
        for (int i = 0; i < HAND_NUM; i++) {
            if (m_TestDealerCard[i] != TEST_CARD_NONE) {
                DrawCard(&m_pDealerCard[i], m_TestDealerCard[i]);
                if (i == 0) {
                    m_pDealerCard[0]->Open(false);
                } else {
                    (*(m_pDealerCard + i))->Close(false);
                }
                (*(m_pDealerCard + i))->m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
                f32 z = i * 0.001f;
                cVec pos(1.0f, DealerCardPos[i].y, DealerCardPos[i].z + z);
                (*(m_pDealerCard + i))->m_pObj->setPos(pos);
            }
        }
        for (int i = 0; i < HAND_NUM; i++) {
            if (m_TestDealerCard[i] == TEST_CARD_NONE) {
                DrawCard(&m_pDealerCard[i], CARD_RANDOM);
                if (i == 0) {
                    m_pDealerCard[0]->Open(false);
                } else {
                    (*(m_pDealerCard + i))->Close(false);
                }
                (*(m_pDealerCard + i))->m_pObj->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
                f32 z = i * 0.001f;
                cVec pos(1.0f, DealerCardPos[i].y, DealerCardPos[i].z + z);
                (*(m_pDealerCard + i))->m_pObj->setPos(pos);
            }
        }
        m_Timer = MOVE_FRAMES;
        m_SubStep++;
        break;
    case 1:
        if (m_Timer == 0) {
            SetBetMove(MOVE_AWAY);
            SetMaxBetMove(MOVE_AWAY);
            SetDealMove(MOVE_AWAY);
            SetExitMove(MOVE_AWAY);
            SetHitMove(MOVE_OUT);
            SetStandMove(MOVE_OUT);
            SetDoubleMove(MOVE_OUT);
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 2:
        if (m_Timer == 0) {
            SetHitMove(MOVE_IN);
            SetStandMove(MOVE_IN);
            if (CoreSave.getGold() >= m_Bet) {
                bitOn(m_Flag, FLAG_CAN_DOUBLE);
                SetDoubleMove(MOVE_IN);
            } else {
                bitOff(m_Flag, FLAG_CAN_DOUBLE);
                SetDoubleMove(MOVE_IN_OFF);
            }
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 3:
        if (m_Timer == 0) {
            m_pPlayerCard[m_PlayerCardNum]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_2, SE_CARD_MOVE, *m_pPlayerCard[m_PlayerCardNum]->m_pObj, 0, 0, 0, 0);
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    case 4: {
        cVec from(PlayerCardPos[m_PlayerCardNum].x + 1.0f, PlayerCardPos[m_PlayerCardNum].y, PlayerCardPos[m_PlayerCardNum].z);
        f32 rate = ((f32)MOVE_FRAMES - m_Timer) / MOVE_FRAMES;
        m_pPlayerCard[m_PlayerCardNum]->m_pObj->m_pPos->x = rate * (PlayerCardPos[m_PlayerCardNum].x - from.x) + from.x;
        if (m_Timer == 0) {
            m_PlayerCardNum++;
            m_pDealerCard[m_DealerCardNum]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_2, SE_CARD_MOVE, *m_pDealerCard[m_DealerCardNum]->m_pObj, 0, 0, 0, 0);
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case 5: {
        cVec from(DealerCardPos[m_DealerCardNum].x + 1.0f, DealerCardPos[m_DealerCardNum].y, DealerCardPos[m_DealerCardNum].z);
        f32 rate = ((f32)MOVE_FRAMES - m_Timer) / MOVE_FRAMES;
        m_pDealerCard[m_DealerCardNum]->m_pObj->m_pPos->x = rate * (DealerCardPos[m_DealerCardNum].x - from.x) + from.x;
        if (m_Timer == 0) {
            m_DealerCardNum++;
            m_pPlayerCard[m_PlayerCardNum]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_2, SE_CARD_MOVE, *m_pPlayerCard[m_PlayerCardNum]->m_pObj, 0, 0, 0, 0);
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case 6: {
        cVec from(PlayerCardPos[m_PlayerCardNum].x + 1.0f, PlayerCardPos[m_PlayerCardNum].y, PlayerCardPos[m_PlayerCardNum].z);
        f32 rate = ((f32)MOVE_FRAMES - m_Timer) / MOVE_FRAMES;
        m_pPlayerCard[m_PlayerCardNum]->m_pObj->m_pPos->x = rate * (PlayerCardPos[m_PlayerCardNum].x - from.x) + from.x;
        if (m_Timer == 0) {
            m_PlayerCardNum++;
            m_pDealerCard[m_DealerCardNum]->m_pObj->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
            Snd.SeCall(SE_BLK_2, SE_CARD_MOVE, *m_pDealerCard[m_DealerCardNum]->m_pObj, 0, 0, 0, 0);
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case 7: {
        cVec from(DealerCardPos[m_DealerCardNum].x + 1.0f, DealerCardPos[m_DealerCardNum].y, DealerCardPos[m_DealerCardNum].z);
        f32 rate = ((f32)MOVE_FRAMES - m_Timer) / MOVE_FRAMES;
        m_pDealerCard[m_DealerCardNum]->m_pObj->m_pPos->x = rate * (DealerCardPos[m_DealerCardNum].x - from.x) + from.x;
        if (m_Timer == 0) {
            m_DealerCardNum++;
            m_Timer = MOVE_FRAMES;
            m_SubStep++;
        } else {
            m_Timer--;
        }
        break;
    }
    case 8:
        if (IsPlayerBlackJack()) {
            SetStep(STEP_BLACK_JACK);
        } else {
            SetStep(STEP_HIT);
        }
        break;
    }
}
