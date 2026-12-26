/* 99.17%, 120 instructions as the game. Only the order in front of the call in the first arm: `addiu $a0, $s0, 0x60` is the second one in the game, `li $a1, 2` the last one.
   Excluded: a pointer or reference to m_Id, locals for the state and for m_ReelNum, an inline function for reelItem (it extends the sign again), permute.py (3 minutes). */
void ColiseumEmSelect::SetStatus(int isDisp) {
    if (IsOpen(m_Entry.m_No, m_Entry.m_Stage)) {
        s16 vitalMax;
        s16 vital;
        s16 heatMax;
        s16 heat;
        if (m_Entry.m_VitalItem != -1) {
            vitalMax = m_Entry.m_VitalItem * 20 + 100;
            vital = m_Entry.m_Vital;
        } else {
            vitalMax = CoreSave.getVitalMax();
            f32 rate = m_Entry.m_Vital;
            if (rate > 100.0f) {
                rate = 100.0f;
            }
            vital = (int)(rate / 100.0f * vitalMax);
        }
        if (m_Entry.m_TensionItem != -1) {
            heatMax = m_Entry.m_TensionItem * 30 + 120;
            heat = (int)m_Entry.m_HeatGage;
        } else {
            heatMax = (int)g_HeatSys.m_HeatGageMax;
            f32 rate = m_Entry.m_HeatGage;
            if (rate > 100.0f) {
                rate = 100.0f;
            }
            heat = (int)(rate / 100.0f * heatMax);
        }
        s16 reelItem = m_Entry.m_ReelItem != -1 ? m_Entry.m_ReelItem : CoreSave.getReelItem();
        m_Id.SetStatus(ColiseumEmSelectId::STATUS_OPEN, vitalMax, vital, heatMax, heat, reelItem, m_Entry.m_ReelNum);
    } else {
        m_Id.SetStatus(ColiseumEmSelectId::STATUS_LOCKED, 0, 0, 0, 0, 0, 0);
    }
}
