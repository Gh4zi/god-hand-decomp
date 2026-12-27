/* 79%. In the loop the original keeps the masks -0x2001, -0x1001, -0x801, -0x401 in registers over the loop and loads -0x4001 inside; ours keeps -0x4001, -0x2001, -0x1001.
   Excluded: offFlag, setFlag(.., false), bitOff, int flags (all the same), one expression (one mask).
   Next: what makes the first mask not worth moving: a call or a second use in front of it. */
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
        cIDWork *pChild = &m_pWork[i];
        if (pWork == pChild->m_pParent) {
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
