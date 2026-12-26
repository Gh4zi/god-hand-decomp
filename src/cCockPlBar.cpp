#include "cCockPlBar.h"
#include "cCoreSave.h"
#include "cHeatSys.h"
#include "gp.h"
#include "memory.h"
#include "mtx.h"
#include "packet.h"
#include "include_asm.h"

void cCockPlBar::systemInit() {
    m_ID.initialize(ID_DATA_COMMON, ID_NO_NONE);
    m_GodID.initialize(ID_DATA_COMMON, ID_NO_PL_BAR_GOD);
    m_LevelID.initialize(ID_DATA_COMMON, ID_NO_PL_BAR_LEVEL);
    m_DangerID.initialize(ID_DATA_COMMON, ID_NO_PL_BAR_DANGER);
    for (u16 i = 0; i < WORK_NUM; i++) {
        m_ID.resetWork(i);
        m_pWork[i] = m_ID.getIDWork(i);
    }
    for (u16 i = 0; i < GOD_WORK_NUM; i++) {
        m_GodID.resetWork(i);
        m_pGodWork[i] = m_GodID.getIDWork(i);
    }
    for (u16 i = 0; i < LEVEL_WORK_NUM; i++) {
        m_LevelID.resetWork(i);
        m_pLevelWork[i] = m_LevelID.getIDWork(i);
    }
    m_ID.startAnim();
    m_DangerID.startAnim();
    m_pWork[WORK_LEVEL]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pWork[WORK_LEVEL + 1]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pWork[WORK_LEVEL + 2]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pWork[WORK_LEVEL + 3]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_Level = CoreSave.getGameLevel();
    field_0x26d = 1;
    field_0x26c = 0;
}

void cCockPlBar::roomInit() {
    m_Flag = 0;
    m_ID.startAnim();
    m_DangerID.startAnim();
    m_pWork[WORK_LEVEL]->hide();
    m_pWork[WORK_LEVEL + 1]->hide();
    m_pWork[WORK_LEVEL + 2]->hide();
    m_pWork[WORK_LEVEL + 3]->hide();
    m_GodID.startAnim();
    m_LevelID.restartAnim();
    m_LevelID.setAnim(0);
    m_LevelRate = 0.0f;
    m_Level = CoreSave.getGameLevel();
    if (m_Level == 4) {
        m_Level = 3;
    } else if (m_Level == 5) {
        m_Level = 4;
    }
    m_Level--;
    m_pWork[WORK_LEVEL + m_Level]->show();
    m_ID.restartWorkAnim(m_pWork[WORK_LEVEL + m_Level], 0);
    m_pLevelWork[LEVEL_WORK_CHANGE]->hide();
    m_pLevelWork[LEVEL_WORK_DOWN]->hide();
    m_pLevelWork[LEVEL_WORK_UP]->hide();
    m_pWork[WORK_LEVEL]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pWork[WORK_LEVEL + 1]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pWork[WORK_LEVEL + 2]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pWork[WORK_LEVEL + 3]->m_Flag |= cIDWork::FLAG_COLOR_END;
    m_pLevelWork[LEVEL_WORK_NO]->m_Flag |= cIDWork::FLAG_SCALE_END;
    m_pLevelWork[LEVEL_WORK_NO]->m_ScaleX = 0.75f;
    m_pLevelWork[LEVEL_WORK_NO]->m_ScaleY = 0.75f;
    m_GodItemNum = CoreSave.getGodItemNum();
    int num = CoreSave.getGodItemNum();
    for (int i = 0; i < GOD_ITEM_NUM; i++) {
        if (i < num) {
            m_pGodWork[GOD_WORK_ITEM + i]->show();
        } else {
            m_pGodWork[GOD_WORK_ITEM + i]->hide();
        }
    }
    m_HeatRate = g_HeatSys.GetHeatGageRate();
    m_HeatRateDisp = g_HeatSys.GetHeatGageRate();
    m_pGodWork[GOD_WORK_USE]->hide();
    m_pGodWork[GOD_WORK_USE + 1]->hide();
    m_pGodWork[GOD_WORK_USE + 2]->hide();
    m_pGodWork[GOD_WORK_USE + 3]->hide();
    m_pGodWork[GOD_WORK_USE + 4]->hide();
    m_pGodWork[GOD_WORK_USE + 5]->hide();
    m_pWork[WORK_RECOVER]->hide();
    m_pWork[WORK_CHANGE]->hide();
    m_ID.restartWorkAnim(m_pWork[WORK_HEAT_LIGHT], 1);
    m_pWork[WORK_HEAT_LIGHT]->m_Color.c.a = 0;
    m_LevelID.restartWorkAnim(m_pLevelWork[LEVEL_WORK_DAMAGE], 1);
    m_pLevelWork[LEVEL_WORK_DAMAGE]->m_Color.c.a = 0;
    m_LevelID.restartWorkAnim(m_pLevelWork[10], 1);
    m_pLevelWork[10]->m_Color.c.a = 0;
    m_LevelID.restartWorkAnim(m_pLevelWork[11], 1);
    m_pLevelWork[11]->m_Color.c.a = 0x80;
    m_IsHeatAlphaUp = 0;
}

INCLUDE_ASM(move__10cCockPlBar);

void cCockPlBar::trans() {
    m_LevelID.trans();
    f32 ang = 0.115f;
    GP_INFO info;
        info.m_Uv[0] = 0.87043f;
    info.m_Uv[1] = 0.0f;
    info.m_Uv[2] = 0.999999f;
    info.m_Uv[3] = 0.06145f;
    info.m_Flag = GP_INFO::UV_RECT;
    u32 *pTex = IDManager->getCommonTexAddr(ID_TEX_GAME_LEVEL);
    cVec center(46.0f, 394.0f, 0.0f);
    cVec dir(5.0f, 40.0f, 0.0f);
    cMatrix mtx;
    cVec pos[LEVEL_POINT_NUM];
    f32 s[LEVEL_POINT_NUM];
    f32 t[LEVEL_POINT_NUM];
    pos[0] = center;
    s[0] = 0.0f;
    t[0] = 1.0f;
    pos[1] = center + dir;
    s[1] = 0.0f;
    t[1] = 0.0f;
    m_LevelRate = CoreSave.getGameLevelRate();
    ang *= m_LevelRate;
    memset(mtx.m, 0, sizeof(mtx.m));
    mtx.m[0][0] = 1.0f;
    mtx.m[1][1] = 1.0f;
    mtx.m[2][2] = 1.0f;
    mtx.m[3][3] = 1.0f;
    cVec rot(0.0f, 0.0f, ang);
    MtxRotVec(mtx, rot);
    for (int i = 2; i < LEVEL_POINT_NUM; i++) {
        dir *= mtx;
        pos[i].x = dir.x * 0.9f + center.x;
        pos[i].y = dir.y + center.y;
        s[i] = m_LevelRate * ((i - 1.0f) / 31.0f);
        t[i] = 0.0f;
    }
    GP_FAN_WORK *pWork = Gp_draw_fan((f32(*)[4])pos, s, t, LEVEL_POINT_NUM, 0x80808080, 1, pTex, STENCIL_COCKPIT_ADDR, 0x1CF0, &info, OT_TYPE_6, 5);
    if (pWork) {
        pWork->test.data = 0x3001D;
    }
    m_ID.trans();
    m_GodID.trans();
    if ((f32)CoreSave.getVital() / (f32)CoreSave.getVitalMax() < 0.2f) {
        m_DangerID.trans();
    }
}

void cCockPlBar::initData() {
    roomInit();
}
