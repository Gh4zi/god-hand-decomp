/* func_00000DE0, r604.
   54%: the frame is 0xE0, needs 0x90. Excluded: while (!a || b) and while (1) with break for the first wait. Next: the first call must be getArmState and g_Sce the first address ($s0), then the fade with its own 0.0f as argument in front of the loop. */
#include "../../../src/modules/r604.cpp"

/* the burning arm was turned to the other side: the way opens */
static void taskOpen() {
    while (1) {
        if (bitCk(&Sys.m_Flag5ec, BIT_ARM_FIRE) && getArmState() == cOl2b::STATE_CLOSE) {
            break;
        }
        Sce()->sleep(1);
    }
    Sce()->waitEventStartOk();
    Sce()->startSoftEvent(SOFT_EVENT_0);
    Sce()->setCam("A00");
    setArm(ARM_INIT);
    Sce()->sleep(20);
    SetEffect(eEffDataType_1, eEffId_2, 0, 0, -1, (cObj *)-1);
    Snd.SeCall(SE_BLK_2, 224, -1, -1, 0, 0);
    Sce()->sleep(130);
    displayScrollLayer(LAYER_10, true);
    f32 alpha = 0.0f;
    setAlphaScrollLayer(LAYER_10, alpha);
    while (alpha < 1.0f) {
        alpha += 0.01f;
        setAlphaScrollLayer(LAYER_10, alpha);
        Sce()->sleep(1);
    }
    setAlphaScrollLayer(LAYER_10, 1.0f);
    Sce()->waitCam();
    Sce()->endSoftEvent();
    setArm(ARM_FIRE_END);
    g_RoomSave.m_pSave->m_Flag |= ROOM_FLAG_OPEN;
    cVec pos(0.46f, -7.73f, -107.01f);
    cVec ang(0.0f, 3.11f, 0.0f);
    SaveManager()->setCheckPoint(false, &pos, &ang);
    Sce()->sleep(1);
    r6xx_setLever("Lever01", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
    r6xx_setLever("Lever02", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
    g_CollScr.SetCollEnable("EX_FLR01", true);
    g_CollScr.SetCollEnable("EX_WAL01", true);
    g_CollScr.SetCollEnable("ST_WAL01", false);
    Sce()->taskExec(func_00000878, -1);
    Sce()->exit();
}
