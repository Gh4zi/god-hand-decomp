/* 98.26%, 115 of 115. Only the load of m_pTex[frame][i] stands in front of load() in both loops, the game has it behind the call. With `int tex = load(..)` in front of pTex the order is right, but
   the first loop (44 instructions in loops.py) then no longer takes this + 0x300 out: one constant fewer in front of it or three instructions fewer in the loop would do. Excluded: int texNo, no texNo, no local for file, permute.py */
void MESH::setExtraTexture(int no) {
    if (!Sys.m_pExtraTex) {
        return;
    }
    if (m_Flag & TEX_ARCHIVE) {
        cMeshData data(m_pData);
        int num = data.getPartNum();
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (texNo != MESH_DATA::TEX_NONE) {
                const void *file = SearchData2((u32 *)Sys.m_pExtraTex, (const u32 *)"T32", (const u32 *)"TM2", texNo);
                                TEX_PACKET *pTex = m_pTex[frame][i];
                pTex->tex0 = cVram_work.getTex0(cVram_work.load(file, no));
            }
        }
    } else {
        cMeshData data(m_pData);
        int num = data.getPartNum();
        int frame = Sys.m_FrameNo & 1;
        for (int i = 0; i < num; i++) {
            cMeshPart part(data.getPart(i));
            u8 texNo = part.getTexNo();
            if (texNo != MESH_DATA::TEX_NONE) {
                const void *file = cVram_work.getPicture(Sys.m_pExtraTex, texNo);
                                TEX_PACKET *pTex = m_pTex[frame][i];
                pTex->tex0 = cVram_work.getTex0(cVram_work.load(file, no));
            }
        }
    }
}
