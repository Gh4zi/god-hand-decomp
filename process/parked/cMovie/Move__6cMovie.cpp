/* MATCHES (92 of 92) with the option -mvu0-use-vf0-vf15 (process/leads/vu0_option.md); without it 51%. To land as it stands when the option is in config/compiler.json.
   The 1 of `m_IsMove = 1` has to be another variable (isMove, set at the top, too): else the loop pass joins it with the 1 of `1 << i`, which then gets a register of its own. */
void cMovie::Move() {
    bool isMove = false;
    m_IsMove = isMove;
    cMoviePlayer *pPlayer = m_pPlayer;
    for (int i = 0; i < PLAYER_NUM; i++, pPlayer++) {
        if (!pPlayer->isUse()) {
            if (m_Id[i]) {
                m_Id[i] = 0;
                if (m_StopGame) {
                    m_StopGame &= ~(1 << i);
                    if (m_StopGame == 0) {
                        bitOffTop(&Sys.m_StopFlag2, 8);
                        bitOffTop(&Sys.m_StopFlag2, 0);
                        bitOffTop(&Sys.m_StopFlag2, 1);
                        bitOffTop(&Sys.m_StopFlag2, 2);
                        bitOffTop(&Sys.m_StopFlag2, 3);
                        bitOffTop(&Sys.m_StopFlag2, 7);
                        bitOffTop(&Sys.m_StopFlag2, 5);
                        bitOffTop(&Sys.m_StopFlag2, 4);
                    }
                }
            }
        } else {
            pPlayer->Move();
            isMove = true;
            m_IsMove = isMove;
        }
    }
}
