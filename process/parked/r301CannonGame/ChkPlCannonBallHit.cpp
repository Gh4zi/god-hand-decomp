/* MATCH with -mvu0-use-vf0-vf15: lands together with the option, see process/leads/rooms.md (r301CannonGame, IsFlag). */
void cR301CannonGame::ChkPlCannonBallHit() {
    pl00 *pl = (pl00 *)Getplayer();
    if (!pl) {
        return;
    }
    for (int i = 0; i < BALL_NUM; i++) {
        if (m_pBall[i] && m_pBall[i]->IsFlag(cR301CannonBall::BIT_MISS)) {
            cVec pos;
            m_pBall[i]->GetPos(pos);
            if (getLengthXZ(pos - *pl->m_pPos) <= 1.5f) {
                pl->SetCannonDamage();
                m_pBall[i]->Delete();
                m_pBall[i] = NULL;
                bitOn(m_Flag, BIT_PL_DAMAGE);
                break;
            }
        }
    }
}
