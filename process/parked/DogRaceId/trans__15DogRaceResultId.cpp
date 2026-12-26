/* 99.2%: see trans__12DogRaceBetId.cpp. */
void DogRaceResultId::trans() {
    GP_INFO info;
    info.m_Flag = GP_INFO::UV_RECT;
    cVec pos[4];
    cVec min;
    cVec max;
    min = cVec(-1.0f, -1.0f, 0.0f);
    max = cVec(513.0f, 448.0f, 0.0f);
    u32 *pTex = IDManager->getTexAddr((eIdData)ID_DATA_DOG_RACE, 1);
    pos[0].set(min.x, min.y, 0.0f, 1.0f);
    pos[1].set(max.x, min.y, 0.0f, 1.0f);
    pos[2].set(min.x, max.y, 0.0f, 1.0f);
    pos[3].set(max.x, max.y, 0.0f, 1.0f);
    info.m_Uv[0] = 0.0f;
    info.m_Uv[1] = 0.0f;
    info.m_Uv[2] = 1.0f;
    info.m_Uv[3] = 0.875f;
    GP_FT4_WORK *pPacket = (GP_FT4_WORK *)Gp_draw_polyFT4((f32(*)[4])pos, 0x80808080, 1, pTex, STENCIL_COCKPIT_ADDR, 0x1CF0, &info, (eOtType)0, 5);
    if (pPacket) {
        pPacket->test.data = 0x3001D;
    }
    m_Id.trans();
}
