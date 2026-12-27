/* 97.78%, 90 of 90 instructions. Open: the counter of the loop (li $a2,0x96) stands one store too early. Excluded: 200 orders of the assignments,
   eight forms of the loop. Next: something that delays the constant (another type of the table m_Entry, an inline function for one entry). */
void cVram::beginFrame() {
    printf(80, 88, 0, 5, "TexObj num:%d/%d", m_TexNum, TEX_MAX);
    printf(80, 96, 0, 5, "Textag:%d :: ClutTag:%d :: TotalTAG:%d/%d", m_ImageNum, m_ClutNum, m_ImageNum + m_ClutNum, TRANS_MAX / 2);
    printf(80, 112, 0, 5, "DEF   :T32 0x%08X::CLUT 0x%08X", m_Pos[0].tbp, m_Pos[0].cbp);
    printf(80, 120, 0, 5, "ALPHA :T32 0x%08X::CLUT 0x%08X", m_Pos[2].tbp, m_Pos[2].cbp);
    printf(80, 128, 0, 5, "COKPIT:T32 0x%08X::CLUT 0x%08X", m_Pos[1].tbp, m_Pos[1].cbp);
    m_Tbp = FRAME_TBP;
    m_Cbp = FRAME_CBP;
    m_TexNum = 0;
    m_Pos[0].tbp = FRAME_TBP;
    m_Pos[0].cbp = FRAME_CBP;
    m_Pos[1].tbp = FRAME_TBP;
    m_Pos[1].cbp = FRAME_CBP;
    m_Pos[2].tbp = FRAME_TBP;
    m_Pos[2].cbp = FRAME_CBP;
    m_TransNum = 0;
    for (int i = ENTRY_MAX; i != 0; i--) {
        m_Entry[0][i - 1].pFile = ENTRY_FREE;
        m_Entry[1][i - 1].pFile = ENTRY_FREE;
        m_Entry[2][i - 1].pFile = ENTRY_FREE;
    }
    m_ImageNum = 0;
    m_ClutNum = 0;
}
