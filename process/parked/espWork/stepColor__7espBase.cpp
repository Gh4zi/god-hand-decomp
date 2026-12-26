/* 83.5%, 515 instructions for 514; the second half (COLOR_TYPE_FADE) agrees. Needs the two inline functions below in espBase.
   Open: m_PatNum goes through an s16 variable (lh; sll; sra; bltzl), the copies of ESP_COLOR use $t2 / $t3 in the game, the loop holds (int)m_PatCnt and 0.0f in other registers.
   Next: `s16 num = m_PatNum` as parameter of getKeyColor / getKeyAlpha, m_PatCnt as the other one. */
    ESP_COLOR getKeyColor() {
        if (m_ColorKey.color[0].time == 1.0f) {
            return ESP_COLOR(m_ColorKey.color[0].r, m_ColorKey.color[0].g, m_ColorKey.color[0].b, 1.0f);
        }
        int frame = (int)m_PatCnt;
        for (u32 i = 0; i < 3; i++) {
            if (field_0x208 > 0.0f) {
                return m_BaseColor;
            }
            f32 now;
            if (m_ColorStart) {
                now = (frame + m_ColorStart) % m_PatNum;
            } else {
                now = frame;
            }
            f32 end = (int)(m_ColorKey.color[i + 1].time * m_PatNum + 0.0001f);
            if (now <= end) {
                f32 rate = (m_PatCnt / m_PatNum - m_ColorKey.color[i].time) / (m_ColorKey.color[i + 1].time - m_ColorKey.color[i].time);
                ESP_COLOR a(m_ColorKey.color[i].r, m_ColorKey.color[i].g, m_ColorKey.color[i].b, 1.0f);
                ESP_COLOR b(m_ColorKey.color[i + 1].r, m_ColorKey.color[i + 1].g, m_ColorKey.color[i + 1].b, 1.0f);
                return a * (1.0f - rate) + b * rate;
            }
        }
        return ESP_COLOR(1.0f, 1.0f, 1.0f, 1.0f);
    }
    f32 getKeyAlpha() {
        if (m_ColorKey.alpha[0].time == 1.0f) {
            return m_ColorKey.alpha[0].value;
        }
        for (u32 i = 0; i < 3; i++) {
            if ((int)(m_ColorKey.alpha[i + 1].time * m_PatNum + 0.0001f) >= (int)m_PatCnt) {
                f32 rate = (m_PatCnt / m_PatNum - m_ColorKey.alpha[i].time) / (m_ColorKey.alpha[i + 1].time - m_ColorKey.alpha[i].time);
                return m_ColorKey.alpha[i].value * (1.0f - rate) + m_ColorKey.alpha[i + 1].value * rate;
            }
        }
        return 1.0f;
    }

int espBase::stepColor() {
    switch (m_ColorType) {
    case COLOR_TYPE_KEY:
        if (m_PatNum < 0) {
            return 0;
        }
        m_Color = getKeyColor();
        m_Color.a = getKeyAlpha();
        if (m_ColorFlag & 1) {
            m_Color.r *= m_Tint[0] / 255.0f;
            m_Color.g *= m_Tint[1] / 255.0f;
            m_Color.b *= m_Tint[2] / 255.0f;
            m_Color.a *= m_Tint[3] / 255.0f;
        }
        break;
    case COLOR_TYPE_FADE:
        if (m_PatNo > m_pEst->m_FadeStart) {
            if (m_PatNo < m_pEst->m_FadeStart + m_pEst->m_FadeStay) {
                return 0;
            }
            if (ESP_IS_SCALED) {
                m_Color.r -= m_ColorFade.sub[0] * (EspSys.m_SpeedRate * Sys.m_SpeedRate);
                m_Color.g -= m_ColorFade.sub[1] * (EspSys.m_SpeedRate * Sys.m_SpeedRate);
                m_Color.b -= m_ColorFade.sub[2] * (EspSys.m_SpeedRate * Sys.m_SpeedRate);
                m_Color.a -= m_ColorFade.sub[3] * (EspSys.m_SpeedRate * Sys.m_SpeedRate);
            } else {
                m_Color.r *= m_ColorFade.keep[0];
                m_Color.g *= m_ColorFade.keep[1];
                m_Color.b *= m_ColorFade.keep[2];
                m_Color.a *= m_ColorFade.keep[3];
            }
            if (m_Color.r > 1.0f) {
                m_Color.r = 1.0f;
            }
            if (m_Color.g > 1.0f) {
                m_Color.g = 1.0f;
            }
            if (m_Color.b > 1.0f) {
                m_Color.b = 1.0f;
            }
            if (m_Color.a > 1.0f) {
                m_Color.a = 1.0f;
            }
            if (m_Color.a < 0.005f) {
                kill();
                return 1;
            }
            if (!(m_pEst->m_Flag2 & EST_DATA::FLAG2_OWN_SPEED)) {
                ESP_COLOR next(m_Color.r * m_ColorFade.keep[0], m_Color.g * m_ColorFade.keep[1], m_Color.b * m_ColorFade.keep[2], m_Color.a * m_ColorFade.keep[3]);
                m_ColorFade.sub[0] = m_Color.r - next.r;
                m_ColorFade.sub[1] = m_Color.g - next.g;
                m_ColorFade.sub[2] = m_Color.b - next.b;
                m_ColorFade.sub[3] = m_Color.a - next.a;
            }
            return 0;
        }
        if (m_pEst->m_FadeStart) {
            f32 rate = m_PatCnt / m_pEst->m_FadeStart;
            if (rate > 1.0f) {
                rate = 1.0f;
            }
            m_Color.a = m_ColorFade.color[3] * rate;
        } else {
            return 0;
        }
        break;
    default:
        printEffErr(this, "ESP_ID[%d] : m_col_type[%d] invalid.", m_EspId, m_ColorType);
        break;
    }
    return 0;
}
