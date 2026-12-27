/* 90.2%. Only the constant 1.5f stays in the loop; the game takes 1.0f ($f21) and 1.5f ($f20) out of it.
   tools/loops.py: the second pass of loop.c sees 63 instructions, 61 or fewer are needed (ChkCannonBallReflect has 60 and matches with the same helper getLengthXZ).
   Excluded: break or return, continue, a local for the distance (no change); a local for 1.5f (it goes out, but behind the other registers: 95%);
   a reference to m_pBall[i]; getLengthXZ with two arguments (other stack places). Next idea: what stands behind the hit (Delete, NULL, the flag) as one inline function of the
   game class that is shared with ChkMastCannonBallHit, which lacks the same thing. */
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
