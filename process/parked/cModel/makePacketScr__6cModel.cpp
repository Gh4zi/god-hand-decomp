/* 98.73%, all operations the same: the mask 0xFFFFFFF of DMA_ADDR is taken out of the loop as the last constant (`lui $s5` behind the address of World_light_work), here as the first.
   `u64 tag`, which nobody uses, is not of the game: without it the mask (life 1) stays in the loop, 78.98%. A local `u32 mask` gives the same code as `tag`.
   Excluded: 150 orders of the assignments, ten spellings of the tag. In makePacketRate, which matches, the mask is used twice and stays in the loop.
   Counted: the mask with life 1 stays also when the loop is 14 instructions shorter; life 2 or 3 (`u32 mask`, an inline with the mask as parameter) leaves in the first pass;
   the tag at any later place is worse (77 to 83%). So it must have life 2 in a loop of more than 84 instructions that the second pass finds shorter, or another reason.
   Next: something that takes the mask out in the second pass of `loop` or puts its first use behind the first DMA_TAG_CNT (tools/loops.py). */
int cModel::makePacketScr() {
    int frame = 0;
    u32 size = sizeof(PACKET) * 2 + sizeof(MTX_PACKET) * 2 + m_PartsNum * sizeof(cParts *);
    u8 *p = (u8 *)allocFrom(size, 64, m_pHeap);
    if (!p) {
        return 0;
    }
    m_pPacketMem = p;
    m_pPacket[0] = (PACKET *)p;
    p += sizeof(PACKET);
    m_pPacket[1] = (PACKET *)p;
    p += sizeof(PACKET);
    m_pMtxPacket[0] = (MTX_PACKET *)p;
    p += sizeof(MTX_PACKET);
    m_pMtxPacket[1] = (MTX_PACKET *)p;
    p += sizeof(MTX_PACKET);
    m_ppParts = (cParts **)p;
    cParts *parts = m_pNext;
    int i = 0;
    do {
        if (i >= m_PartsNum) {
            break;
        }
        m_ppParts[i] = parts;
        parts = parts->m_pNext;
        i++;
    } while (parts);
    do {
        PACKET *packet = m_pPacket[frame];
        MTX_PACKET *mtx = m_pMtxPacket[frame];
        u64 tag = DMA_ADDR(packet);
        if (!packet || !mtx) {
            return 0;
        }
        packet->m_Mtx.dma = DMA_ADDR(mtx) | DMA_TAG_REF | 21;
        packet->m_Mtx.vif[0] = VIF1_NOP;
        packet->m_Mtx.vif[1] = VIF1_NOP;
        mtx->vif[0] = VIF1_NOP;
        mtx->vif[1] = VIF1_NOP;
        mtx->vif[2] = VIF1_STCYCL | VIF1_CYCLE(4, 4);
        mtx->vif[3] = VIF1_UNPACK_V4_32 | 20 << 16;
        packet->m_Direct.dma = DMA_TAG_CNT | 2;
        packet->m_Direct.vif[0] = VIF1_FLUSH;
        packet->m_Direct.vif[1] = VIF1_DIRECT | 2;
        packet->m_Gif = SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1);
        packet->m_GifRegs[0] = SCE_GIF_PACKED_AD;
        packet->m_GifRegs[1] = 0;
        packet->m_FogCol = SCE_GS_SET_FOGCOL(World_light_work.m_R1, World_light_work.m_G1, World_light_work.m_B1);
        packet->m_FogColAddr = SCE_GS_FOGCOL;
        packet->m_Skin.dma = DMA_TAG_CNT;
        packet->m_Skin.vif[0] = VIF1_NOP;
        packet->m_Skin.vif[1] = VIF1_NOP;
        packet->m_Prg[0].dma = DMA_TAG_CNT;
        packet->m_Prg[0].vif[0] = VIF1_NOP;
        packet->m_Prg[0].vif[1] = VIF1_NOP;
        packet->m_Prg[1].dma = DMA_TAG_CNT;
        packet->m_Prg[1].vif[0] = VIF1_NOP;
        packet->m_Prg[1].vif[1] = VIF1_NOP;
        setModelRefTag(this, 4, frame);
        for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
            setMeshRefTag(mesh, 0x80000004, frame);
        }
        packet->m_Last.dma = DMA_TAG_END;
        packet->m_Last.vif[0] = VIF1_NOP;
        packet->m_Last.vif[1] = VIF1_FLUSH;
    } while (++frame != 2);
    return 1;
}
