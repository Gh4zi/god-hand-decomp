/* main:0x123160. the shape of the code is known; the smaller of the rate and 1.0f is an inline that takes both by reference (1.0f stands in the stack frame). Next: that inline in range.h, then compare. */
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
                if (bitTest(cam->m_Flag, 1)) {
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
