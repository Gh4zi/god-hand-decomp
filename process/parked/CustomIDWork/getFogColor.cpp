/* getFogColor__11cWorldLightP4cVecPUlf
   49%. The address of each colour is calculated again (lui, addu), so each conversion is a block of its own that ends in a join; an inline with const f32 & gives that but the address with the full offset ("ori"), see getFogRate */
void cWorldLight::getFogColor(cVec *pFog, u64 *pColor, f32 depth) {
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
    f32 fog;
    if (depth > 0.0f) {
        fog = (m_FogNear / (m_FogFar - m_FogNear) + 1.0f - depth / (m_FogFar - m_FogNear)) * 255.0f;
    } else {
        fog = 255.0f;
    }
    if (fog < 0.0f) {
        fog = 0.0f;
    }
    if (fog > 255.0f) {
        fog = 255.0f;
    }
    pFog[1].w = fog;
}
