/* MATCH with -mvu0-use-vf0-vf15: lands together with the option, see process/leads/rooms.md (r301CannonGame, IsFlag). */
void cR301CannonGame::ChkMastCannonBallHit() {
    if (!m_pMast) {
        return;
    }
    if (m_MastHitTimer) {
        m_MastHitTimer--;
        return;
    }
    for (int i = 0; i < BALL_NUM; i++) {
        if (m_pBall[i] && m_pBall[i]->IsFlag(cR301CannonBall::BIT_REFLECT)) {
            cVec mastPos = *m_pMast->m_pPos;
            cVec pos;
            m_pBall[i]->GetPos(pos);
            f32 y = pos.y;
            mastPos.y = 0.0f;
            pos.y = 0.0f;
            if (getLengthXZ(mastPos - pos) <= 5.0f) {
                cVec effPos = mastPos;
                effPos.y = y;
                SetEffectPos(eEffDataType_1, eEffId_5, NULL, effPos, 1.0f, -1);
                Snd.SeCall(SE_BLK_0, 0x5B, effPos, 0, 0);
                m_MastHitNum++;
                m_MastHitTimer = 10;
                m_WaveHitNum++;
                m_pBall[i]->Delete();
                m_pBall[i] = NULL;
                break;
            }
        }
    }
}
