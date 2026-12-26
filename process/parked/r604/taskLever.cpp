/* func_000010E0, r604.
   90%, same length: g_Sce gets $s4, needs $s3 (the last registers are swapped). Excluded: the flag of the room as & and as bitCk. Next: the end of the loop, whose test of the flag must be bltz to the code behind the loop. */
#include "../../../src/modules/r604.cpp"

/* each lever turns the arm to its side and lets the other one go back */
static void taskLever() {
    while (1) {
        if (!bitCk(&Sys.m_Flag5ec, BIT_FIRE) && isFireStart()) {
            bitOn(Sys.m_Flag5ec, BIT_FIRE);
            Sce()->waitEventStartOk();
            showArm(ARM_CAM_FIRE);
        }
        if (isArmActive()) {
            r6xx_setLever("Lever01", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
            r6xx_setLever("Lever02", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
            Sce()->sleep(1);
            continue;
        }
        if (!bitCk(&Sys.m_Flag5ec, BIT_ARM_OPEN)) {
            r6xx_setLever("Lever01", R6XX_OBJ_UNLOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
        }
        if (!bitCk(&Sys.m_Flag5ec, BIT_ARM_CLOSE)) {
            r6xx_setLever("Lever02", R6XX_OBJ_UNLOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
        }
        if (!bitCk(&Sys.m_Flag5ec, BIT_ARM_OPEN) && getArmState() != cOl2b::STATE_OPEN && r6xx_isOpenLever("Lever01")) {
            bitOn(Sys.m_Flag5ec, BIT_ARM_OPEN);
            r6xx_setLever("Lever01", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
            r6xx_setLever("Lever02", R6XX_OBJ_UNLOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
            r6xx_setLever("Lever02", R6XX_OBJ_CLOSE, R6XX_ROT_NONE, R6XX_ROT_NONE);
            Sce()->waitEventStartOk();
            setArm(ARM_OPEN);
            showArm(ARM_CAM_OPEN);
            bitOff(Sys.m_Flag5ec, BIT_ARM_CLOSE);
            Sce()->sleep(30);
            continue;
        }
        if (!bitCk(&Sys.m_Flag5ec, BIT_ARM_CLOSE) && getArmState() != cOl2b::STATE_CLOSE && r6xx_isOpenLever("Lever02")) {
            bitOn(Sys.m_Flag5ec, BIT_ARM_CLOSE);
            r6xx_setLever("Lever02", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
            r6xx_setLever("Lever01", R6XX_OBJ_UNLOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
            r6xx_setLever("Lever01", R6XX_OBJ_CLOSE, R6XX_ROT_NONE, R6XX_ROT_NONE);
            Sce()->waitEventStartOk();
            setArm(ARM_CLOSE);
            showArm(ARM_CAM_CLOSE);
            bitOff(Sys.m_Flag5ec, BIT_ARM_OPEN);
            Sce()->sleep(30);
            continue;
        }
        if ((bitCk(&Sys.m_Flag5ec, BIT_ARM_FIRE) && getArmState() == cOl2b::STATE_CLOSE) ||
            bitCk(&g_RoomSave.m_pSave->m_Flag, 31)) {
            break;
        }
        Sce()->sleep(1);
    }
    r6xx_setLever("Lever01", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
    r6xx_setLever("Lever02", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
    Sce()->exit();
}
