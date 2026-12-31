/* MATCH with the option -mvu0-use-vf0-vf15 (process/leads/vu0_option.md): goes into the source as soon as the option is in the build. */
void cIDBase::restartWorkAnim(cIDWork *pWork, u16 isEnd) {
    m_AnimCount = 0;
    field_0x1d = 0;
    field_0x1e = 0;
    if (pWork == 0) {
        return;
    }
    pWork->resetCount();
    setTexAnim(pWork);
    setPosAnim(pWork);
    setScaleAnim(pWork);
    setRotAnim(pWork);
    setColorAnim(pWork);
    moveTex(pWork);
    movePos(pWork);
    moveScale(pWork);
    moveRot(pWork);
    moveColor(pWork);
    if (isEnd == 0) {
        pWork->clearEnd();
    } else {
        pWork->m_Flag |= cIDWork::FLAG_TEX_END | cIDWork::FLAG_POS_END | cIDWork::FLAG_SCALE_END | cIDWork::FLAG_ROT_END | cIDWork::FLAG_COLOR_END;
    }
    for (int i = 0; i < m_WorkNum; i++) {
        if (pWork == m_pWork[i].m_pParent) {
            cIDWork *pChild = &m_pWork[i];
            pChild->resetCount();
            setTexAnim(pChild);
            setPosAnim(pChild);
            setScaleAnim(pChild);
            setRotAnim(pChild);
            setColorAnim(pChild);
            moveTex(pChild);
            movePos(pChild);
            moveScale(pChild);
            moveRot(pChild);
            moveColor(pChild);
            pChild->clearEnd();
        }
    }
}
