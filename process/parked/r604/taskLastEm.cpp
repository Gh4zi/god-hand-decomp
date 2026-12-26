/* func_00000878, r604.
   80%, 178 instructions, needs 172. Excluded: the message number as ? : and as if / else with two stores. Next: the store of m_MessNo is one (sh behind the join, the number in $v0): a local for the number; isGodUsed = 0 is set in the delay slot of waitCam, its test stays a branch. */
#include "../../../src/modules/r604.cpp"

/* The message at the place where the enemy died depends on whether the player used the heat mode or a god item. */
static void taskLastEm() {
    cEmWrap em(0);
    g_EmSet.setEm(em.m_No);
    em.setDropItem((eObjId)0xA23);
    g_EmManage.GetEm(em.m_No)->setNoLost();
    while (!g_SceAt.isHit(AT_LAST_EM, SCE_HIT_0)) {
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Snd.SetBgmState(BGM_STATE_1);
    em.setSuspend(false);
    Sce()->setCam("A08");
    Sce()->sleep(15);
    cVec pos(-0.07f, -6.2f, -168.2f);
    if (!em.CkActive()) {
        em.setGoto(pos, EM00_GOTO_2, 0, 999999.9f);
    }
    int isGodUsed = false;
    Sce()->waitCam();
    Sce()->endSoftEvent();
    u32 itemNum = CoreSave.getGodItemNum();
    while (!em.isDead()) {
        if (!isGodUsed) {
            u32 num = CoreSave.getGodItemNum();
            if (g_HeatSys.m_HeatMode || num < itemNum) {
                isGodUsed = true;
            }
            if (num > itemNum) {
                itemNum = num;
            }
        }
        Sce()->sleep(1);
    }
    pos = em.getPos();
    Room()->m_Mess.AtInit(SCE_AT_MESS, AREA_HIT_1, AREA_TRG_8, ACT_TYPE_2);
    Room()->m_Mess.AreaSet(pos, 2.0f, 2.0f, AREA_TYPE_1);
    if (isGodUsed) {
        Room()->m_Mess.m_Mess.m_MessNo = 0x1001;
    } else {
        Room()->m_Mess.m_Mess.m_MessNo = 0x1000;
    }
    g_SceAt.addUnitData(&Room()->m_Mess, SCE_PRIORITY_1, 0, -1);
    Snd.SetBgmState(BGM_STATE_0);
    Sce()->exit();
}
