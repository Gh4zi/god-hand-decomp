/* cCockPlBar::move(), 99.53%, 1057 instructions in both, only five stack offsets differ: &m_GodID lies at 0($sp), the game has it at 4($sp), &m_DangerID the other way round.
   Cause (tools/gcse.py): the pass numbers both by a hash table whose size follows the number of instructions in front of it: ours 1001 -> 503, the game's order needs 505 or 507,
   that is about four instructions more that vanish later. Excluded: locals for the vitality, setters for one member, the flag tests written otherwise, order of the declarations.
   Next idea: several such setters together, watching the size with tools/gcse.py; the statics belong in front of systemInit() when it lands. */
static f32 VitalShake = 0.0f; /* how far WORK_VITAL_FRAME is from its place, 1 to 0 */
static inline f32 &getVitalShake() { return VitalShake; }
static u8 LevelChangeCount = 0; /* frames since the level changed */
static u8 IsLevelDown = 1;
static inline void setLevelDown(int isDown) { IsLevelDown = isDown; }

void cCockPlBar::move() {
    static f32 vitalFrameY = m_pWork[WORK_VITAL_FRAME]->m_Y;
    f32 rate;
    int i;
    if (!(m_Flag & FLAG_START)) {
        m_Vital = CoreSave.getVital();
        m_HeatRate = g_HeatSys.GetHeatGageRate();
        m_HeatRateDisp = g_HeatSys.GetHeatGageRate();
        m_Flag |= FLAG_START;
        m_pWork[WORK_VITAL_DAMAGE]->hide();
        m_pWork[WORK_VITAL_DAMAGE2]->hide();
        m_pWork[WORK_DAMAGE]->hide();
        m_pWork[WORK_CHANGE]->hide();
        rate = (f32)CoreSave.getVital() / (f32)CoreSave.getVitalMax();
        m_pLevelWork[LEVEL_WORK_VITAL_80]->m_Color.c.a = 0x80;
        m_pLevelWork[LEVEL_WORK_VITAL_50]->m_Color.c.a = 0x80;
        m_pLevelWork[LEVEL_WORK_VITAL_25]->m_Color.c.a = 0x80;
        m_pWork[WORK_HEAT]->m_Flag |= cIDWork::FLAG_COLOR_END;
        m_pWork[WORK_HEAT]->m_Flag |= cIDWork::FLAG_COLOR_END;
        m_pWork[WORK_HEAT]->m_Flag |= cIDWork::FLAG_COLOR_END;
        m_Flag |= FLAG_VITAL_80;
        m_Flag |= FLAG_VITAL_50;
        m_Flag |= FLAG_VITAL_25;
        if (rate < 0.8f) {
            m_pLevelWork[LEVEL_WORK_VITAL_80]->show();
        } else {
            m_pLevelWork[LEVEL_WORK_VITAL_80]->hide();
        }
        if (rate < 0.5f) {
            m_pLevelWork[LEVEL_WORK_VITAL_50]->show();
        } else {
            m_pLevelWork[LEVEL_WORK_VITAL_50]->hide();
        }
        if (rate < 0.25f) {
            m_pLevelWork[LEVEL_WORK_VITAL_25]->show();
        } else {
            m_pLevelWork[LEVEL_WORK_VITAL_25]->hide();
        }
    }
    if (CoreSave.getVital() < m_Vital) {
        m_LevelID.setAnim(1);
        getVitalShake() = 1.0f;
        m_pWork[WORK_VITAL_DAMAGE]->m_ScaleX = m_pWork[WORK_VITAL]->m_ScaleX;
        m_pWork[WORK_VITAL_DAMAGE2]->m_ScaleX = m_pWork[WORK_VITAL]->m_ScaleX;
        m_pWork[WORK_VITAL_DAMAGE]->show();
        m_pWork[WORK_VITAL_DAMAGE2]->show();
        m_pWork[WORK_DAMAGE]->show();
        m_pWork[WORK_CHANGE]->show();
        m_ID.restartWorkAnim(m_pWork[WORK_VITAL_DAMAGE], 0);
        m_ID.restartWorkAnim(m_pWork[WORK_VITAL_DAMAGE2], 0);
        m_ID.restartWorkAnim(m_pWork[WORK_DAMAGE], 0);
        m_ID.restartWorkAnim(m_pWork[WORK_CHANGE], 0);
    } else if (CoreSave.getVital() > m_Vital) {
        m_LevelID.setAnim(1);
        getVitalShake() = 1.0f;
        m_pWork[WORK_VITAL_DAMAGE]->m_ScaleX = m_pWork[WORK_VITAL]->m_ScaleX;
        m_pWork[WORK_VITAL_DAMAGE2]->m_ScaleX = m_pWork[WORK_VITAL]->m_ScaleX;
        m_pWork[WORK_VITAL_DAMAGE]->show();
        m_pWork[WORK_VITAL_DAMAGE2]->show();
        m_pWork[WORK_RECOVER]->show();
        m_pWork[WORK_CHANGE]->show();
        m_ID.restartWorkAnim(m_pWork[WORK_VITAL_DAMAGE], 0);
        m_ID.restartWorkAnim(m_pWork[WORK_VITAL_DAMAGE2], 0);
        m_ID.restartWorkAnim(m_pWork[WORK_RECOVER], 0);
        m_ID.restartWorkAnim(m_pWork[WORK_CHANGE], 0);
    }
    m_pWork[WORK_VITAL_FRAME]->m_Y = vitalFrameY + getVitalShake() * 5.0f;
    getVitalShake() *= -0.8f;
    rate = (f32)CoreSave.getVital() / (f32)CoreSave.getVitalMax();
    m_pWork[WORK_VITAL]->m_ScaleX = rate;
    if (CoreSave.getVital() < m_Vital) {
        m_pWork[WORK_VITAL_END]->m_X = m_pWork[WORK_VITAL]->m_DispX + m_pWork[WORK_VITAL]->m_W * m_pWork[WORK_VITAL]->m_DispScaleX - 8.0f;
        m_ID.restartWorkAnim(m_pWork[WORK_VITAL_END], 0);
        m_pWork[WORK_VITAL_END]->show();
    } else if ((m_pWork[WORK_VITAL_END]->m_Flag & cIDWork::FLAG_COLOR_END) || m_Vital == CoreSave.getVital()) {
        m_pWork[WORK_VITAL_END]->hide();
    }
    if (m_IsHeatAlphaUp == 1 && !g_HeatSys.isHeatMode()) {
        m_HeatAlpha += 3;
        if (m_HeatAlpha > 0x4C) {
            m_HeatAlpha = 0x4C;
            m_IsHeatAlphaUp = 0;
        }
    } else if (!g_HeatSys.isHeatMode()) {
        int alpha = m_HeatAlpha - 3;
        if (alpha < 0) {
            m_HeatAlpha = 0;
            m_IsHeatAlphaUp = 1;
        } else {
            m_HeatAlpha = alpha;
        }
    }
    if (m_HeatRate != g_HeatSys.GetHeatGageRate() && m_pWork[WORK_HEAT_LIGHT]->isHide()) {
        m_pWork[WORK_HEAT_LIGHT]->show();
        m_pWork[WORK_HEAT_LIGHT]->m_ScaleX = 1.0f;
        m_IsHeatAlphaUp = 1;
        m_HeatAlpha = 0;
    } else if (m_HeatAlpha == 0) {
        m_pWork[WORK_HEAT_LIGHT]->hide();
    }
    m_HeatRate = g_HeatSys.GetHeatGageRate();
    m_HeatRateDisp -= (m_HeatRateDisp - m_HeatRate) * 0.1f;
    m_pWork[WORK_HEAT]->m_ScaleX = m_HeatRateDisp;
    if (m_HeatRate - m_HeatRateDisp >= 0.05f && !(m_Flag & FLAG_HEAT_SE)) {
        if (m_Flag & FLAG_HEAT_UP) {
            m_HeatSe = Snd.SeCall(SE_BLK_0, 0x163, -1, -1, 0, 0);
            m_Flag |= FLAG_HEAT_SE;
        }
    }
    if (m_HeatRate - m_HeatRateDisp < 0.01f && (m_Flag & FLAG_HEAT_SE)) {
        if (m_HeatSe != 0) {
            Snd.SeStop((eSndId)m_HeatSe);
        }
        m_Flag &= ~FLAG_HEAT_SE;
        m_Flag &= ~FLAG_HEAT_UP;
    }
    m_pWork[WORK_HEAT_MAX]->hide();
    m_pWork[WORK_HEAT_LIGHT]->m_Color.c.a = m_HeatAlpha;
    if (g_HeatSys.m_HeatMode) {
        m_pWork[WORK_HEAT_LIGHT]->show();
        m_pWork[WORK_HEAT_MAX]->show();
        m_pWork[WORK_HEAT]->m_ScaleX = m_HeatRate;
        m_pWork[WORK_HEAT_LIGHT]->m_ScaleX = m_HeatRate;
        m_pWork[WORK_HEAT_LIGHT]->m_Color.c.a = (g_HeatSys.getHeatGage() - g_HeatSys.GetHeatGageMin()) / (g_HeatSys.getHeatGageMax() - g_HeatSys.GetHeatGageMin()) * 128.0f;
    } else if (m_pWork[WORK_HEAT]->m_ScaleX > 0.999f && g_HeatSys.GetHeatLv() == 1) {
        m_pWork[WORK_HEAT_MAX]->show();
    } else if (g_HeatSys.m_HeatGage >= 240.0f && g_HeatSys.GetHeatLv() == 1) {
        m_pWork[WORK_HEAT_COLOR]->m_Color.rgba = 0x80808080;
    } else if (g_HeatSys.m_HeatGage >= 120.0f && g_HeatSys.GetHeatLv() == 1) {
        m_pWork[WORK_HEAT_COLOR]->m_Color.rgba = 0x804E6060;
    } else {
        m_pWork[WORK_HEAT_COLOR]->m_Color.rgba = 0x80744042;
    }
    u32 itemNum = m_GodItemNum;
    if (CoreSave.getGodItemNum() < itemNum) {
        for (i = CoreSave.getGodItemNum(); i < m_GodItemNum; i++) {
            m_GodID.restartWorkAnim(m_pGodWork[GOD_WORK_USE + i], 0);
            m_GodID.restartWorkAnim(m_pGodWork[GOD_WORK_ITEM + m_GodItemNum - 1], 0);
            m_pGodWork[GOD_WORK_USE + i]->show();
        }
    }
    for (i = 0; i < GOD_ITEM_NUM; i++) {
        if (i < m_GodItemNum) {
            m_pGodWork[GOD_WORK_ITEM + i]->show();
        } else {
            m_pGodWork[GOD_WORK_ITEM + i]->hide();
        }
        if (i < CoreSave.getReelItem()) {
            m_pGodWork[GOD_WORK_REEL + i]->show();
        } else {
            m_pGodWork[GOD_WORK_REEL + i]->hide();
        }
    }
    m_GodItemNum = CoreSave.getGodItemNum();
    u16 level = CoreSave.getGameLevel();
    if (level == 4) {
        level = 3;
    } else if (level == 5) {
        level = 4;
    }
    level--;
    if (m_Level != level) {
        m_LevelID.setAnim(1);
        if (!(m_Flag & FLAG_LEVEL_CHANGE)) {
            m_Flag |= FLAG_LEVEL_CHANGE;
            m_ID.restartWorkAnim(m_pWork[WORK_LEVEL + m_Level], 0);
        }
        if (m_pWork[WORK_LEVEL + m_Level]->m_Flag & cIDWork::FLAG_COLOR_END) {
            m_ID.restartWorkAnim(m_pWork[WORK_LEVEL + level], 0);
            m_pWork[WORK_LEVEL + level]->show();
            m_pWork[WORK_LEVEL + m_Level]->hide();
            m_pWork[WORK_LEVEL + level]->m_Flag |= cIDWork::FLAG_COLOR_END;
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_NO], 0);
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_CHANGE], 0);
            m_pLevelWork[LEVEL_WORK_CHANGE]->show();
            LevelChangeCount++;
            if (level < m_Level) {
                Snd.SeCall(SE_BLK_0, 0x38, -1, -1, 0, 0);
                setLevelDown(1);
            } else if (level > m_Level) {
                Snd.SeCall(SE_BLK_0, 0x35, -1, -1, 0, 0);
                setLevelDown(0);
            }
            m_Level = level;
            m_Flag &= ~FLAG_LEVEL_CHANGE;
        }
    } else if (m_Flag & FLAG_LEVEL_CHANGE) {
        m_ID.restartWorkAnim(m_pWork[WORK_LEVEL + m_Level], 0);
        m_pWork[WORK_LEVEL + m_Level]->m_Flag |= cIDWork::FLAG_COLOR_END;
    }
    if (LevelChangeCount != 0) {
        LevelChangeCount++;
        if (LevelChangeCount == 15 && CoreSave.getVital() > 0) {
            if (IsLevelDown == 1) {
                m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_DOWN], 0);
                m_pLevelWork[LEVEL_WORK_DOWN]->show();
            } else {
                m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_UP], 0);
                m_pLevelWork[LEVEL_WORK_UP]->show();
            }
            LevelChangeCount = 0;
        }
    }
    m_pLevelWork[LEVEL_WORK_NO]->m_Number = m_Level + 1;
    if (m_Level == 3) {
        m_pLevelWork[LEVEL_WORK_NO]->hide();
        m_pLevelWork[LEVEL_WORK_MAX]->show();
        if (m_Vital != CoreSave.getVital()) {
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_DAMAGE], 0);
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_CHANGE], 0);
            m_pLevelWork[LEVEL_WORK_CHANGE]->show();
        }
        if (rate < 0.8f && !(m_Flag & FLAG_VITAL_80)) {
            m_pLevelWork[LEVEL_WORK_VITAL_80]->show();
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_VITAL_80], 0);
            m_Flag |= FLAG_VITAL_80;
        } else if (rate > 0.8f) {
            m_Flag &= ~FLAG_VITAL_80;
            m_pLevelWork[LEVEL_WORK_VITAL_80]->hide();
        }
        if (rate < 0.5f && !(m_Flag & FLAG_VITAL_50)) {
            m_pLevelWork[LEVEL_WORK_VITAL_50]->show();
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_VITAL_50], 0);
            m_Flag |= FLAG_VITAL_50;
        } else if (rate > 0.5f) {
            m_Flag &= ~FLAG_VITAL_50;
            m_pLevelWork[LEVEL_WORK_VITAL_50]->hide();
        }
        if (rate < 0.25f && !(m_Flag & FLAG_VITAL_25)) {
            m_pLevelWork[LEVEL_WORK_VITAL_25]->show();
            m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_VITAL_25], 0);
            m_Flag |= FLAG_VITAL_25;
        } else if (rate > 0.25f) {
            m_Flag &= ~FLAG_VITAL_25;
            m_pLevelWork[LEVEL_WORK_VITAL_25]->hide();
        }
    } else {
        m_pLevelWork[LEVEL_WORK_NO]->show();
        m_pLevelWork[LEVEL_WORK_MAX]->hide();
    }
    CoreSave.calcVitalMax();
    m_pWork[WORK_VITAL_FRAME]->m_ScaleX = ((f32)CoreSave.getVitalMax() - 100.0f) / 260.0f * 2.6f + 1.0f;
    m_pWork[WORK_HEAT_FRAME]->m_ScaleX = (g_HeatSys.m_HeatGageMax - 120.0f) / 150.0f * 1.25f + 1.0f;
    m_Vital = CoreSave.getVital();
    m_ID.move();
    m_GodID.move();
    m_LevelID.move();
    m_DangerID.move();
    m_Flag &= ~FLAG_HEAT_UP;
}
