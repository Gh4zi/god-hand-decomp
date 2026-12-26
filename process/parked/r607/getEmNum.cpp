/* r607 0x19A8 getEmNum (how many enemies of the kind that brings a torch are there), 33 of 33 instructions, 51.5%.
   The game holds 0x201 in a register in front of the loop (xor), here it is an immediate (xori); the pointer of the list moves by one register.
   Excluded: a local for the number at three places, an inline function with the number as parameter, `!=` with continue, while.
   Next idea: a second use of the number that the compiler removes later. */
static int getEmNum() {
    int num = 0;

    for (EM_NODE *p = g_EmManage.m_List.m_pTop; p; p = p->m_pNext) {
        cEmBase *em = p->m_pEm;
        if (em && isIdInRange(em->m_Id, OBJ_ID_EM, OBJ_ID_OM) && !isIdInRange(em->m_Id, OBJ_ID_DEVIL, OBJ_ID_OM) &&
            em->field_0x564 == OBJ_ID_EM01) {
            num++;
        }
    }
    return num;
}
