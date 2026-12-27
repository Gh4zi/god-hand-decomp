/* 57%, only one text tried: read it as a good first version. What the picture shows is sure (calls, constants, places).
   Open: how front and dir are filled (copies through 0x30 and 0x40 of the stack), the corners (cVec::set or single members), and the order around the test of depth. */
void cIDBase::transBoard(cIDWork *pWork) {
    u32 *pTex = pWork->m_pTex ? pWork->m_pTex : IDSys->pManager->getTexAddr((eIdData)pWork->m_TexData, pWork->m_TexNo + 1);
    cVec front(*(const cVec *)V0001);
    cVec dir(*(const cVec *)V0001);
    sceVu0ApplyMatrix(front.v, CamWork()->m_ScreenMtx.m, m_WorldPos.v);
    if (front.z / front.w < 0.0f) {
        return;
    }
    front = CamWork()->m_Target - CamWork()->m_Pos;
    front.w = 1.0f;
    cVec d = m_WorldPos - CamWork()->m_Pos;
    dir.set(d.x, d.y, d.z, 1.0f);
    f32 length = sqrtf(capVu0LengthSq(front));
    f32 depth = sceVu0InnerProduct(front.v, dir.v) / length;
    /* what comes nearer than the point the camera looks at fades away */
    if (depth < length) {
        if (depth < 0.0f) {
            pWork->m_DispColor.rgba &= 0x00FFFFFF;
        }
        u32 color = pWork->m_DispColor.rgba;
        f32 rate = depth / length * 0.5f;
        pWork->m_DispColor.rgba = (color & 0x00FFFFFF) | (u32)((f32)((color & 0xFF000000) >> 24) * rate) << 24;
    }
    cVec pos[4];
    GP_INFO info;
    f32 left = -0.5f;
    f32 top = -0.5f;
    f32 right = 0.5f;
    f32 bottom = 0.5f;
    info.m_Flag = GP_INFO::UV_RECT;
    switch (pWork->m_Align) {
    case 1:
        left = -1.0f;
        top = -1.0f;
        right = 0.0f;
        bottom = 0.0f;
        break;
    case 2:
        left = 1.0f;
        top = -1.0f;
        right = 0.0f;
        bottom = 0.0f;
        break;
    case 3:
        left = -1.0f;
        top = 0.0f;
        right = 0.0f;
        bottom = 1.0f;
        break;
    case 4:
        left = 0.0f;
        top = 0.0f;
        right = 1.0f;
        bottom = 1.0f;
        break;
    }
    cVec min;
    cVec max;
    min.v = V0001;
    max.v = V0001;
    min.x = (-(pWork->m_DispX - SCREEN_CENTER_X) + pWork->getDispSize().x * left) * m_Scale + m_Offset.x;
    min.y = (-(pWork->m_DispY - SCREEN_CENTER_Y) + pWork->getDispSize().y * top) * m_Scale + m_Offset.y;
    max.x = (-(pWork->m_DispX - SCREEN_CENTER_X) + pWork->getDispSize().x * right) * m_Scale + m_Offset.x;
    max.y = (-(pWork->m_DispY - SCREEN_CENTER_Y) + pWork->getDispSize().y * bottom) * m_Scale + m_Offset.y;
    pos[0].set(min.x, min.y, min.z, 1.0f);
    pos[1].set(max.x, min.y, min.z, 1.0f);
    pos[2].set(min.x, max.y, min.z, 1.0f);
    pos[3].set(max.x, max.y, min.z, 1.0f);
    cMatrix view;
    cMatrix inv;
    sceVu0CopyMatrix(view.m, CamWork()->m_ViewMtx.m);
    view.m[3][0] = 0.0f;
    view.m[3][1] = 0.0f;
    view.m[3][2] = 0.0f;
    MtxInverse(inv, view);
    for (u16 i = 0; i < 4; i++) {
        sceVu0ApplyMatrix(pos[i].v, inv.m, pos[i].v);
        sceVu0AddVector(pos[i].v, pos[i].v, m_WorldPos.v);
        pos[i].w = 1.0f;
    }
    info.m_Uv[0] = pWork->m_U1;
    info.m_Uv[1] = pWork->m_V1;
    info.m_Uv[2] = pWork->m_U0;
    info.m_Uv[3] = pWork->m_V0;
    GP_FT4_WORK *p = (GP_FT4_WORK *)Gp_draw_polyFT4((const f32 (*)[4])pos, pWork->m_DispColor.rgba, 0, pTex, 0x3800, 0x1CF0, &info, OT_TYPE_6, m_OtNo);
    if (p) {
        p->test.data = SCE_GS_SET_TEST(1, 6, 0, 0, 0, 0, 1, 2);
    }
}
