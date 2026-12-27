/* func_00002358 (taskTicketDoor), r000.
   82%: at the start of the inner block the game copies the upper half of the address of g_Sce into a second register ($s2 = $s1) and uses the copy for the
   first exit(); ours uses one register for all. Excluded: switch, an inline function for the block or its end, do while (0), a local for the answer, permute.py for 4 minutes. Next: what stands around g_Sce in the block (a loop that is not run?). */
#include "../../../src/modules/r000.cpp"

/* the tickets are given back at the door */
extern "C" void func_00002358(void) {
    Sce()->execUpCut(0x101C, (const char *)0, false, 0, 1);
    if (getMessage()->m_Answer == 0) {
        CoreSave.setCasinoTicketNum(0);
        s16 num = CoreSave.getCasinoTicketNum();
        getCockpit()->m_Item.setTicketNum(num);
        g_SceAt.AtDataReset(g_SceAt.getUnit(AT_TICKET_0));
        g_SceAt.AtDataReset(g_SceAt.getUnit(AT_TICKET_1));
        Door.getJumpData(2, 0, 2, false, 0);
        Door.setDoorJump();
        Sce()->exit();
    }
    Sce()->exit();
}
