/* cCockRoulette::moveSelect(), 494 of 494 instructions, 98.79%: the same instructions, 11 places in another order, all in front of the two loops.
   The helpers below are stand-ins (their form is not proven, no version for src/): what is proven is only what loop.c needs.
   Proven: one `s16 i` for the three loops; `next` is a variable of its own; m_LightColor is stored first; the key is tested in both arms of the language; `ofs` with the test behind it.
   Loop 1 (184 instructions, T about 128 - 3 per constant moved): m_pTex, m_Used, 0x303030, 0x808080 live 2 or longer, m_Cost and m_pWork[0][4] only 1.
   Loop 2 (108): m_pWork[0][4] is taken out in the first run too, so it lives 2 or longer there (`getRow`).
   Left: 0xFF000000 and 0x00FFFFFF stand in front of 0x303030 / 0x808080 in the game, ours (the colour is an argument) has them behind. Wanted: a form that loads the mask first
   and still has a dropped instruction or a note between the load of the colour and its `or`.
   Excluded for the colour: written out (life 1, 83.8%), r / g / b as arguments (const folding: 80 to 84%), RGB(r, g, b) as an inline function, const u32 &, a bit field, the mask in a local;
   the whole body of both loops as one inline function (83.8%); the body doubled in the arms (69 to 77%, not joined again). */
static inline void setRgb(cIDWork *p, u32 rgb) { p->m_Color.rgba = (p->m_Color.rgba & 0xFF000000) | rgb; }
static inline void setWorkTex(cIDWork *p, u32 *pTex) { p->m_pTex = pTex; }
static inline int isUsed(u8 *pUsed, int no) { return pUsed[no] & 1; }
static inline cIDWork *getRow(cIDWork **p, int i) { return p[i * 5]; }
struct TexList { u32 *m[35]; u32 *&operator[](int i) { return m[i]; } };
struct CostList { s16 m[35]; s16 &operator[](int i) { return m[i]; } };
#define AT(TYPE, list) (*(TYPE *)list)

void cCockRoulette::moveSelect() {
    m_ScrollY *= 0.7f;
    m_Rate *= 0.7f;
    if (m_ScrollY < 1.0f) {
        m_pWork[4][WORK_BASE]->m_Flag |= 1 << cIDWork::NO_3;
    }
    if (Sys.m_Key.m_Push & 0x0003010000000000UL) {
        m_Rate = 1.0f;
        m_ScrollY = 32.0f;
        m_pWork[4][WORK_BASE]->offFlag(1 << cIDWork::NO_3);
        m_Select++;
        if (m_Select >= m_SkillNum) {
            m_Select = 0;
        }
    }
    s16 no;
    s16 i;
    if (m_ScrollY > 1.0f) {
        m_pWork[0][WORK_BASE]->m_X = (m_PosX[4] - m_PosX[0]) * (1.0f - m_Rate) + m_PosX[0];
        m_pWork[0][WORK_BASE]->m_ScaleX = ReelScale[0] * m_Rate;
        m_pWork[0][WORK_BASE]->m_ScaleY = ReelScale[0] * m_Rate;
        no = m_Select - 1;
        if (no < 0) {
            no = m_SkillNum - 1;
        }
    } else {
        m_pWork[0][WORK_BASE]->m_X = m_PosX[0];
        m_pWork[0][WORK_BASE]->m_ScaleX = ReelScale[0];
        m_pWork[0][WORK_BASE]->m_ScaleY = ReelScale[0];
        no = m_Select;
    }
    m_pWork[4][WORK_BASE]->m_X = (m_PosX[3] - m_PosX[4]) * (1.0f - m_Rate) + m_PosX[4];
    m_pWork[4][WORK_BASE]->m_ScaleX = ReelScale[3] * (1.0f - m_Rate);
    m_pWork[4][WORK_BASE]->m_ScaleY = ReelScale[3] * (1.0f - m_Rate);
    for (i = 0; i < REEL_NUM; i++) {
        if (i != 0 && i != 4 && m_ScrollY > 1.0f) {
            m_pWork[i][WORK_BASE]->m_X = (m_PosX[i - 1] - m_PosX[i]) * (1.0f - m_Rate) + m_PosX[i];
            m_pWork[i][WORK_BASE]->m_Y = m_PosY[i - 1] + m_ScrollY;
            m_pWork[i][WORK_BASE]->m_ScaleX = (ReelScale[i - 1] - ReelScale[i]) * (1.0f - m_Rate) + ReelScale[i];
            m_pWork[i][WORK_BASE]->m_ScaleY = (ReelScale[i - 1] - ReelScale[i]) * (1.0f - m_Rate) + ReelScale[i];
        } else if (i != 0 && i != 4) {
            m_pWork[i][WORK_BASE]->m_X = m_PosX[i];
            m_pWork[i][WORK_BASE]->m_Y = m_PosY[i];
            m_pWork[i][WORK_BASE]->m_ScaleX = ReelScale[i];
            m_pWork[i][WORK_BASE]->m_ScaleY = ReelScale[i];
        }
        setWorkTex(m_pWork[i][WORK_SKILL], AT(TexList, m_pTex)[no]);
        if (isUsed(m_Used, no)) {
            setRgb(m_pWork[i][WORK_SKILL], 0x303030);
        } else {
            setRgb(m_pWork[i][WORK_SKILL], 0x808080);
        }
        m_pWork[i][WORK_COST]->m_Number = m_Cost[no];
        int ofs = 0;
        if (m_ScrollY > 1.0f) {
            ofs = 1;
        }
        if (i == ofs + 1) {
        m_pWork[i][WORK_BASE]->m_Color.rgba = (m_pWork[i][WORK_BASE]->m_Color.rgba & 0x00FFFFFF) | 0x80000000;
        } else {
        m_pWork[i][WORK_BASE]->m_Color.rgba = (m_pWork[i][WORK_BASE]->m_Color.rgba & 0x00FFFFFF) | 0x50000000;
        }
        m_pWork[i][WORK_SKILL]->m_U0 = SkillUv[0][0];
        m_pWork[i][WORK_SKILL]->m_V0 = SkillUv[0][1];
        m_pWork[i][WORK_SKILL]->m_U1 = SkillUv[0][2];
        m_pWork[i][WORK_SKILL]->m_V1 = SkillUv[0][3];
        no++;
        if (no >= m_SkillNum) {
            no = 0;
        }
    }
    if (m_Flag & FLAG_CLOSE) {
        m_Mode = MODE_CLOSE;
        m_Step = 0;
        return;
    }
    s16 next = m_Select + 1;
    if (next >= m_SkillNum) {
        next = 0;
    }
    if ((Sys.m_Language == cSys::LANGUAGE_JP ? (Sys.m_Key.m_Push & 0x0000000800000000UL) : (Sys.m_Key.m_Push & 0x0000000A00000000UL)) || (m_Flag & FLAG_DECIDE)) {
        if (!(m_Used[next] & 1)) {
            m_Mode++;
            m_Step = 0;
            m_ReelID[1].restartWorkAnim(m_pWork[1][WORK_LIGHT], 0);
            m_ReelID[1].restartAnim();
            m_pWork[1][WORK_LIGHT]->show();
            m_LightColor = m_BaseColor = ID_COLOR_DEFAULT;
            if (m_ScrollY > 1.0f) {
                m_pWork[4][WORK_BASE]->offFlag(1 << cIDWork::NO_3);
                m_pWork[0][WORK_BASE]->m_ScaleX = 1.0f;
                m_pWork[0][WORK_BASE]->m_ScaleY = 1.0f;
                no = m_Select;
                for (i = 0; i < REEL_NUM; i++) {
                    if (i == 1) {
                        m_pWork[1][WORK_BASE]->m_Color.rgba = m_pWork[1][WORK_BASE]->m_pParam->m_Color.rgba;
                    } else {
                        m_pWork[i][WORK_BASE]->m_Color.rgba = 0x50808080;
                    }
                    m_pWork[i][WORK_BASE]->m_X = m_PosX[i];
                    m_pWork[i][WORK_BASE]->m_Y = m_PosY[i];
                    m_pWork[i][WORK_BASE]->m_ScaleX = ReelScale[i];
                    m_pWork[i][WORK_BASE]->m_ScaleY = ReelScale[i];
                    setWorkTex(m_pWork[i][WORK_SKILL], AT(TexList, m_pTex)[no]);
                    if (isUsed(m_Used, no)) {
                        setRgb(m_pWork[i][WORK_SKILL], 0x303030);
                    } else {
                        setRgb(m_pWork[i][WORK_SKILL], 0x808080);
                    }
                    getRow(&m_pWork[0][WORK_COST], i)->m_Number = AT(CostList, m_Cost)[no];
                    m_pWork[i][WORK_SKILL]->m_U0 = SkillUv[0][0];
                    m_pWork[i][WORK_SKILL]->m_V0 = SkillUv[0][1];
                    m_pWork[i][WORK_SKILL]->m_U1 = SkillUv[0][2];
                    m_pWork[i][WORK_SKILL]->m_V1 = SkillUv[0][3];
                    no++;
                    if (no >= m_SkillNum) {
                        no = 0;
                    }
                }
            }
            m_pWork[1][WORK_SKILL]->m_U0 = SkillUv[1][0];
            m_pWork[1][WORK_SKILL]->m_V0 = SkillUv[1][1];
            m_pWork[1][WORK_SKILL]->m_U1 = SkillUv[1][2];
            m_pWork[1][WORK_SKILL]->m_V1 = SkillUv[1][3];
            m_Rate = 1.0f;
            for (i = 0; i < REEL_NUM; i++) {
                m_ReelID[i].move();
            }
        }
    }
}
