/* main:0x123160. 79%, 189 of 190 instructions: MoveParam. The game loads the four limits each from its own address (0x3BD490 to 0x3BD49C), this version from
   the address of MoveParam; the frame has 16 bytes more (1.0f stands twice, at 0x20 and 0x24). Excluded: min as a < b, its arguments exchanged, a switch over the mode.
   Next: the limits as a constant of their own. */
inline f32 min(const f32 &a, const f32 &b) { return b < a ? b : a; }
void pl00::moveAlpha() {
    if (m_PlFlag & PLFLAG_PL03) {
        m_ModelFlag |= MODEL_FADE;
        m_Color.w = 0.0f;
        if (m_pHair) {
            m_pHair->m_Color.w = m_Color.w;
            m_pHair->m_ModelFlag |= MODEL_FADE;
        }
        return;
    }
    if (CamManager.isCk_CamClass(1)) {
        cPlCamera *cam = &CamManager.m_PlCamera;
        if (cam) {
            if (cam->m_Mode == 1) {
                cVec d = cam->m_Pos - *m_pPos;
                f32 rate = (fpuSqrt(d.x * d.x + d.z * d.z) - MoveParam.m_AlphaNear1) / (MoveParam.m_AlphaFar1 - MoveParam.m_AlphaNear1);
                if (rate < 0.0f) {
                    rate = 0.0f;
                }
                m_Color.w = min(rate, 1.0f);
                if (m_Color.w <= 0.99f) {
                    m_ModelFlag |= MODEL_FADE;
                    if (m_pHair) {
                        m_pHair->m_Color.w = m_Color.w;
                        m_pHair->m_ModelFlag |= MODEL_FADE;
                    }
                } else {
                    m_ModelFlag &= ~MODEL_FADE;
                    if (m_pHair) {
                        m_pHair->m_Color.w = m_Color.w;
                        m_pHair->m_ModelFlag &= ~MODEL_FADE;
                    }
                }
            } else if (cam->m_Mode == 0) {
                if (bitTest(cam->m_PlFlag, 1)) {
                    cVec d = cam->m_Pos - *m_pPos;
                    m_Color.w = (fpuSqrt(d.x * d.x + d.z * d.z) - MoveParam.m_AlphaNear) / (MoveParam.m_AlphaFar - MoveParam.m_AlphaNear);
                    if (m_Color.w < 0.0f) {
                        m_Color.w = 0.0f;
                    }
                    m_Color.w = min(m_Color.w, 1.0f);
                    if (m_Color.w <= 0.99f) {
                        m_ModelFlag |= MODEL_FADE;
                        if (m_pHair) {
                            m_pHair->m_Color.w = m_Color.w;
                            m_pHair->m_ModelFlag |= MODEL_FADE;
                        }
                    } else {
                        m_ModelFlag &= ~MODEL_FADE;
                        if (m_pHair) {
                            m_pHair->m_Color.w = m_Color.w;
                            m_pHair->m_ModelFlag &= ~MODEL_FADE;
                        }
                    }
                } else {
                    m_ModelFlag &= ~MODEL_FADE;
                    m_Color.w = 1.0f;
                    if (m_pHair) {
                        m_pHair->m_Color.w = 1.0f;
                        m_pHair->m_ModelFlag &= ~MODEL_FADE;
                    }
                }
            }
        }
    } else {
        m_ModelFlag &= ~MODEL_FADE;
        m_Color.w = 1.0f;
        if (m_pHair) {
            m_pHair->m_Color.w = 1.0f;
            m_pHair->m_ModelFlag &= ~MODEL_FADE;
        }
    }
}
