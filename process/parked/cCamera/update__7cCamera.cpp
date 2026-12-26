/* 49.45% as first written, 271 instructions, 268 in the game. Values and calls are right; the address of view (sp+0x10) lies in a saved register, see cAreaCamManager::calcLookAtRate */
/* The distance of the picture from the eye, in pixels. GUESS: the name */
inline f32 calcScreenDist(f32 fov) {
    return DISPLAY_HF / DISPLAY_SCALE_Y * 0.5f / tanf(fov * PI / 360.0f);
}

/* What lies in the given width and height of the picture is between -w and w behind this matrix. GUESS: the name */
inline void calcClipMatrix(cMatrix &mtx, const cMatrix &viewMtx, f32 fov, f32 width, f32 height, f32 nearZ, f32 farZ) {
    cMatrix view;
    MtxCopy(view, viewMtx);
    f32 dist = calcScreenDist(fov);
    f32 y = height * nearZ / dist;
    f32 x = width * nearZ / dist;
    sceVu0UnitMatrix(mtx);
    mtx.m[2][2] = (farZ + nearZ) / (farZ - nearZ);
    mtx.m[3][2] = -2.0f * farZ * nearZ / (farZ - nearZ);
    mtx.m[2][3] = 1.0f;
    mtx.m[3][3] = 0.0f;
    mtx.m[1][1] = -(2.0f * nearZ / (y + y));
    mtx.m[0][0] = -(2.0f * nearZ / (x + x));
    sceVu0MulMatrix(mtx, mtx, view);
}

void cCamera::update() {
    sceVu0ViewScreenMatrix(m_ProjMtx, calcScreenDist(m_Fov), (f32)DISPLAY_W / 640.0f, DISPLAY_SCALE_Y, 2048.0f, 2048.0f, 1.0f, 2031585.0f / (m_Fov + m_Fov) * 2.0f, 0.1f, 600.0f);
    m_ProjMtx.m[0][0] = -m_ProjMtx.m[0][0];
    m_ProjMtx.m[1][1] = -m_ProjMtx.m[1][1];
    updateView();
    if (m_VibTimeY) {
        m_ViewMtx.m[3][1] += m_VibWidthY * capVu0Sin(m_VibAngleY);
    }
    if (m_VibTimeX) {
        m_ViewMtx.m[3][0] += m_VibWidthX * capVu0Sin(m_VibAngleX);
    }
    MtxMultiply(m_ScreenMtx, m_ProjMtx, m_ViewMtx);
    calcClipMatrix(m_ClipMtx, m_ViewMtx, m_Fov, 512.0f, 448.0f, 0.1f, 600.0f);
    calcClipMatrix(m_ClipMtx2, m_ViewMtx, m_Fov, 512.0f, 448.0f, 0.1f, 600.0f);
    calcClipMatrix(m_ClipMtxWide, m_ViewMtx, m_Fov, 1600.0f, 1600.0f, 0.1f, 600.0f);
}
