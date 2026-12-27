/* 94%, the same as BattleBgmAllPause with cBgm::Resume. */
void cSnd::BattleBgmAllPauseOff(f32 a) {
    for (cBgm *bgm = m_pBgmTop; bgm; bgm = bgm->m_pNext) {
        if (bgm->m_Step != cBgm::STEP_FADE_OUT && (bgm->m_Flag & cBgm::FLAG_SUSPEND_1)) {
            bgm->Resume(a, 0x400000, cBgm::FLAG_SUSPEND_1);
        }
    }
}
