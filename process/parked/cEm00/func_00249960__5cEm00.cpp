/* 94%: the game has the address of g_HeatSys in a register and reads 0x10 from it; a member or an inline function that tests it gives one address. Excluded too: a local pointer, a reference. Also excluded: the pointer set at the top (81%) or in front of the switch (78%).
   The shape `lui; addiu` twice is only the filling of delay slots: the source has ONE load behind the switch, through a pointer whose address stays whole (two uses when "combine" runs, one of them gone later), value in $v1.
   A pointer set in both arms gives 97.6% (value in $v0). Excluded: a constant condition around it, inline tests by value or reference, the test written in the arms as return, break or whole (48 forms). 
   Old next: the address set at the end of both paths of the switch (the game has `lui; addiu` in each). */
void cEm00::func_00249960() {
    u16 flag;

    capVu0MagnitudeSqXZ(*Getplayer()->m_pPos, ArenaCenter);
    m_Flag |= 0x30400;
    switch (m_Rno2) {
    case 0:
        m_IsAttackHit = 0;
        flag = getMotionFlag();
        SetMotion(this, m_pData[3917] + (u32)m_pData, m_pData[3918] + (u32)m_pData, 10, 0.0f, flag, 0);
        if (m_pEm6b) {
            m_pEm6b->setMove_00();
        }
        if (m_pEm6c) {
            m_pEm6c->setMove_00();
        }
        if (m_pEm6c2) {
            m_pEm6c2->setMove_00();
        }
        m_Flag &= ~0x3000000;
        m_Rno2++;
    case 1:
        approachArenaEdge(0.0f);
        moveMotion(this);
        addNullSpeed_Rotation(1.0f);
        addNullSpeed(1.0f);
        break;
    }
    if (!g_HeatSys.m_HeatMode) {
        setNextAttack();
    }
}
