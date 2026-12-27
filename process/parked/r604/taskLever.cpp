/* func_000010E0, r604.
   97.6%, same length. New: isArmState(), a bool inline, gives the xori of the two tests. Stuck: five registers in the last test of the room's flag: the game has the address of
   g_RoomSave in $v1, the save in $v0, the flag in $v1 (bltz), ours $v0, $v1, $a0. Excluded: &, bitCk, isFlag, flagTest, bitTest, (int) < 0, != 0; one if or two; break in either arm.
   Next: a getter for the flags of the room; tools/lreg.py. */
#include "../../../src/modules/r604.cpp"

inline bool isArmState(int state) { return getArmState() == state; }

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
        if (!bitCk(&Sys.m_Flag5ec, BIT_ARM_OPEN) && !isArmState(cOl2b::STATE_OPEN) && r6xx_isOpenLever("Lever01")) {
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
        if (!bitCk(&Sys.m_Flag5ec, BIT_ARM_CLOSE) && !isArmState(cOl2b::STATE_CLOSE) && r6xx_isOpenLever("Lever02")) {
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
        if (bitCk(&Sys.m_Flag5ec, BIT_ARM_FIRE) && getArmState() == cOl2b::STATE_CLOSE) {
            break;
        }
        if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_OPEN) {
            break;
        }
        Sce()->sleep(1);
    }
    r6xx_setLever("Lever01", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
    r6xx_setLever("Lever02", R6XX_OBJ_LOCK, R6XX_ROT_NONE, R6XX_ROT_NONE);
    Sce()->exit();
}
