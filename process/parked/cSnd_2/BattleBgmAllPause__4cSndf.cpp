/* 92%, only the delay slot of the call: the game has `lui $a1` in front and `mov.s $f12` in the slot, ours the other way round. Next: another order of the parameters of cBgm::Suspend (flag first?) or an inline function around it. */
void cSnd::BattleBgmAllPause(f32 a) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->m_Step != cBgm::STEP_FADE_OUT) {
            bgm->Suspend(a, cBgm::FLAG_SUSPEND_1);
        }
    }
}
