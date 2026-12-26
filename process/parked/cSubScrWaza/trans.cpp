/* 99.5%: the address IDManager is loaded before the three lwc1 of `to = cVec(...)`, needs to come after them.
   Excluded: pTex declared above, a local for the manager, set() and constructors for from and to, an array of the two. tools/permute.py, 5 minutes, 10,846 versions: nothing better.
   Next: what stands between `to` and the call, another type for the two corners */
void cSubScrWaza::trans() {
    for (u16 i = 0; i < POWER_NUM; i++) {
        if (m_PowerTime[i]) {
            m_PowerId.getIDWork(0)->m_Y = m_PowerId.getIDWork(0)->m_pParam->m_Y - i * 26;
            m_PowerId.getIDWork(0)->m_Color.c.a = m_PowerTime[i] / 20.0f * 256.0f;
            m_PowerId.getIDWork(0)->m_Number = m_Power[i];
            m_PowerId.move();
            m_PowerId.trans();
        }
    }
    if (m_Cursor == STEP_LIST) {
        m_ListId.trans();
    }
    m_IdBase.trans();
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;
    cVec pos[4];
    cVec from;
    cVec to;
    from = cVec(-1.0f, -1.0f, 0.0f);
    to = cVec(513.0f, 448.0f, 0.0f);
    u32 *pTex = IDManager->getTexAddr((eIdData)ID_DATA_WAZA, 3);
    pos[0].set(from.x, from.y, 0.0f, 1.0f);
    pos[1].set(to.x, from.y, 0.0f, 1.0f);
    pos[2].set(from.x, to.y, 0.0f, 1.0f);
    pos[3].set(to.x, to.y, 0.0f, 1.0f);
    info.m_Uv[0] = 0.0f;
    info.m_Uv[1] = 0.0f;
    info.m_Uv[2] = 1.0f;
    info.m_Uv[3] = 0.875f;
    GP_FT4_WORK *p = (GP_FT4_WORK *)Gp_draw_polyFT4((const f32 (*)[4])pos, ID_COLOR_DEFAULT, 1, pTex, STENCIL_COCKPIT_ADDR, 0x1CF0, &info, (eOtType)0, 5);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, 6, 1, 0, 0, 0, 1, 1);
    }
}
