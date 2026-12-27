/* 47.76%, 268 instructions against 260; the logic and all constants are right, only the form of the pointer and of one vector are open. Two rounds only.
   Stuck: (1) the game goes on with one register for the packet ($s0 = p, p += 0x10 in place, the VU_PACKET is written through it, `daddu $s1, $s0` = the start);
   ours gives each step a register of its own. Next: `p` through inline functions with `u8 *&p`, as putPacketReg of packet.h, and no variable for the VU_PACKET.
   (2) {scrollU, scrollV, 0, 1} is built at sp+0x10, copied to sp+0 with `lq; sq`, then by the loop of an array assignment into clipMtx[3]. A plain `sceVu0FVECTOR` gives no copy,
   the literal `(sceVu0FVECTOR){..}` is stored directly. updateMeshPacketSkin (IK) has the same array assignments. Needs gp.h and `extern cMatrix ScreenMtx;`. */
void cModel::addOtMeshFade(MESH *pMesh, s16 no) {
    int frame = Sys.m_FrameNo & 1;
    int prg = 2;
    if (m_ModelFlag & MODEL_2000) {
        prg = 0x14;
    }
    setModelRefTag(this, prg, frame);
    u8 *p = (u8 *)Gp_alloc(sizeof(PACKET_TAG) * 5 + sizeof(MESH::VU_PACKET));
    void *top = p;
    if (!p) {
        return;
    }
    ((PACKET_TAG *)p)->dma = DMA_TAG_CNT | 13;
    ((PACKET_TAG *)p)->vif[0] = VIF1_NOP;
    ((PACKET_TAG *)p)->vif[1] = VIF1_NOP;
    p += sizeof(PACKET_TAG);
    MESH::VU_PACKET *vu = (MESH::VU_PACKET *)p;
    vu->vif[2] = VIF1_STCYCL | VIF1_CYCLE(4, 4);
    vu->vif[3] = VIF1_UNPACK_V4_32 | 12 << 16 | 200;
    vu->vif[0] = VIF1_NOP;
    vu->vif[1] = VIF1_NOP;
    vu->mtx[0] = V1110;
    vu->mtx[1] = V0000;
    vu->mtx[2] = V0000;
    vu->mtx[3] = V0001;
    vu->texMtx[0] = V0001;
    vu->texMtx[1] = V0001;
    vu->texMtx[2] = V0001;
    vu->texMtx[3] = V1111;
    vu->mtx[1][3] = 255.0f;
    sceVu0CopyMatrix(vu->clipMtx, ScreenMtx);
    sceVu0UnitMatrix(vu->clipMtx);
    sceVu0FVECTOR scroll = {pMesh->m_ScrollU, pMesh->m_ScrollV, 0.0f, 1.0f};
        vu->clipMtx[3] = scroll;
    PACKET_TAG *prgTag = (PACKET_TAG *)(vu + 1);
    p = (u8 *)prgTag;
    ((PACKET_TAG *)p)->dma = DMA_TAG_CNT;
    ((PACKET_TAG *)p)->vif[0] = VIF1_NOP;
    ((PACKET_TAG *)p)->vif[1] = VIF1_NOP;
    p += sizeof(PACKET_TAG);
    PACKET_TAG *startTag = (PACKET_TAG *)p;
    ((PACKET_TAG *)p)->dma = DMA_TAG_CNT;
    ((PACKET_TAG *)p)->vif[0] = VIF1_NOP;
    ((PACKET_TAG *)p)->vif[1] = VIF1_NOP;
    p += sizeof(PACKET_TAG);
    ((PACKET_TAG *)p)->dma = pMesh->m_Gs[frame].tex.dma;
    ((PACKET_TAG *)p)->vif[0] = VIF1_NOP;
    ((PACKET_TAG *)p)->vif[1] = VIF1_NOP;
    p += sizeof(PACKET_TAG);
    ((PACKET_TAG *)p)->dma = 0;
    ((PACKET_TAG *)p)->vif[0] = 0;
    ((PACKET_TAG *)p)->vif[1] = 0;
    setRefTag(&prgTag->dma, &startTag->dma, prg);
    addOtPacket(pMesh->m_Flag, top, p, no);
}
