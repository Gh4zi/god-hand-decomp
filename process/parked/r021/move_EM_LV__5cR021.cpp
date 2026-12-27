/* r021:0xF58 cR021::move_EM_LV(), 90.1%. All but the sum of the gold (twice) is equal.
   Stuck: fold() makes (k1 * 100 + k2 * 150 + ...) * rate of the sum; the game keeps k1 * (rate * 100) + k2 * (rate * 150) + ...,
   the four calls first, then ONE lhu of m_GoldRate, then the four products, then the sum; the address of the static "gold" is there before the calls,
   so the calls stand in the expression that is assigned.
   With a table in .rodata in place of the numbers the shape is right (84%), but the numbers are loaded: something that fold() cannot see through and that
   is a plain constant later. Excluded: unsigned constants and casts, brackets, const int, int locals for the numbers, the rates or the counts,
   an inline function for one product (loads the rate four times) or for the whole sum (the address of "gold" comes later). */

void cR021::move_EM_LV() {
    static int gold = 0;

    switch (m_Step) {
    case STEP_START:
        Snd.SeCall(SE_BLK_0, SE_NO_LINE, -1, -1, 0, 0);
        m_pWork[WORK_EM_NUM]->m_Number = 0;
        m_pWork[WORK_EM_NUM + 1]->m_Number = 0;
        m_pWork[WORK_EM_NUM + 2]->m_Number = 0;
        m_pWork[WORK_EM_NUM + 3]->m_Number = 0;
        m_pWork[WORK_EM_GOLD]->m_Number = 0;
        m_pWork[WORK_EM_RATE]->m_Number = m_GoldRate * 100;
        m_pWork[WORK_EM_RATE + 1]->m_Number = m_GoldRate * 150;
        m_pWork[WORK_EM_RATE + 2]->m_Number = m_GoldRate * 200;
        m_pWork[WORK_EM_RATE + 3]->m_Number = m_GoldRate * 300;
        gold = 0;
        m_Step++;
    case STEP_IN:
        m_pWork[WORK_EM_LV]->m_X -= 80.0f;
        if (m_pWork[WORK_EM_LV]->m_X < m_pWork[WORK_EM_LV]->m_pParam->m_X) {
            m_pWork[WORK_EM_LV]->m_X = m_pWork[WORK_EM_LV]->m_pParam->m_X;
            m_Step++;
        }
        break;
    case STEP_COUNT:
        m_pWork[WORK_EM_NUM]->m_Number += 5;
        if (m_pWork[WORK_EM_NUM]->m_Number > CoreSave.getKillEmNum(1)) {
            m_pWork[WORK_EM_NUM]->m_Number = CoreSave.getKillEmNum(1);
        }
        m_pWork[WORK_EM_NUM + 1]->m_Number += 5;
        if (m_pWork[WORK_EM_NUM + 1]->m_Number > CoreSave.getKillEmNum(2)) {
            m_pWork[WORK_EM_NUM + 1]->m_Number = CoreSave.getKillEmNum(2);
        }
        m_pWork[WORK_EM_NUM + 2]->m_Number += 5;
        if (m_pWork[WORK_EM_NUM + 2]->m_Number > CoreSave.getKillEmNum(3)) {
            m_pWork[WORK_EM_NUM + 2]->m_Number = CoreSave.getKillEmNum(3);
        }
        m_pWork[WORK_EM_NUM + 3]->m_Number += 5;
        if (m_pWork[WORK_EM_NUM + 3]->m_Number > CoreSave.getKillEmNum(5)) {
            m_pWork[WORK_EM_NUM + 3]->m_Number = CoreSave.getKillEmNum(5);
        }
        if (m_pWork[WORK_EM_NUM]->m_Number == CoreSave.getKillEmNum(1) && m_pWork[WORK_EM_NUM + 1]->m_Number == CoreSave.getKillEmNum(2) &&
            m_pWork[WORK_EM_NUM + 2]->m_Number == CoreSave.getKillEmNum(3) && m_pWork[WORK_EM_NUM + 3]->m_Number == CoreSave.getKillEmNum(5)) {
            gold = CoreSave.getKillEmNum(1) * (m_GoldRate * 100) +
               CoreSave.getKillEmNum(2) * (m_GoldRate * 150) +
               CoreSave.getKillEmNum(3) * (m_GoldRate * 200) +
               CoreSave.getKillEmNum(5) * (m_GoldRate * 300);
            m_EmGold = gold;
            m_Step++;
        }
        break;
    case STEP_COUNT_GOLD:
        if (CuntGold(&m_pWork[WORK_EM_GOLD]->m_Number, m_EmGold) || (Sys.m_Key.m_Push & KEY_MENU_DECIDE)) {
            m_pWork[WORK_EM_GOLD]->m_Number = m_EmGold;
            m_Step++;
        }
        break;
    case STEP_END:
        m_Step = 0;
        m_State++;
        break;
    }
    if ((Sys.m_Key.m_Push & KEY_MENU_DECIDE) && m_Step < STEP_END && m_Step != STEP_START) {
        Snd.SeCall(SE_BLK_0, SE_NO_DECIDE, -1, -1, 0, 0);
        m_pWork[WORK_EM_LV]->m_X = m_pWork[WORK_EM_LV]->m_pParam->m_X;
        gold = CoreSave.getKillEmNum(1) * (m_GoldRate * 100) +
               CoreSave.getKillEmNum(2) * (m_GoldRate * 150) +
               CoreSave.getKillEmNum(3) * (m_GoldRate * 200) +
               CoreSave.getKillEmNum(5) * (m_GoldRate * 300);
        m_EmGold = gold;
        m_pWork[WORK_EM_NUM]->m_Number = CoreSave.getKillEmNum(1);
        m_pWork[WORK_EM_NUM + 1]->m_Number = CoreSave.getKillEmNum(2);
        m_pWork[WORK_EM_NUM + 2]->m_Number = CoreSave.getKillEmNum(3);
        m_pWork[WORK_EM_NUM + 3]->m_Number = CoreSave.getKillEmNum(5);
        m_pWork[WORK_EM_GOLD]->m_Number = m_EmGold;
        m_Step = 0;
        m_State++;
    }
}
