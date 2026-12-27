/* getFogRate__11cWorldLightP4cVecPUl
   75% with inline u32 F(const f32 &x) { u32 r = 0; if (!(x < 0.0f)) r = (int)x; return r; } in place of the three ifs: only the full offset ("ori") is too much. By value, as ternary or with two returns: 30 to 68% */
void cWorldLight::getFogRate(cVec *pFog, u64 *pColor) {
    u32 r;
    if (m_FogR < 0.0f) {
        r = 0;
    } else {
        r = (int)m_FogR;
    }
    u32 g;
    if (m_FogG < 0.0f) {
        g = 0;
    } else {
        g = (int)m_FogG;
    }
    u32 b;
    if (m_FogB < 0.0f) {
        b = 0;
    } else {
        b = (int)m_FogB;
    }
    *pColor = (u64)r | (u64)g << 8 | (u64)b << 16;
    pFog[0].w = (m_FogNear / (m_FogFar - m_FogNear) + 1.0f) * 255.0f;
    pFog[1].w = -255.0f / (m_FogFar - m_FogNear);
}
