/* 70.58%, 495 instructions against 503, compiled once: all calls and constants are right. Needs gp.h and display.h; addOtPacket stands in cModel.h.
   Open in the first difference: `last = NULL` / `alpha` get other registers in the prologue; the flag of the first mesh is read with `lbu; dsrl 7` without `andi`;
   the two `Gp_alloc` packets go on in one register ($s1), here not. Next: the packets with `*p++` macros, and compare again. */
void cModel::Tag_set_rate(int no, bool isFar) {
    int frame = Sys.m_FrameNo & 1;
    int alpha = max((int)(getAlpha() * 128.0f) - 1, 0);
    if (m_ModelFlag & MODEL_FADE) {
        setTestReg(SCE_GS_SET_TEST(1, 6, alpha, 0, 0, 0, 1, 2), frame);
    } else {
        bool isSort = flagTest(getMeshPtr(0)->m_Flag, 7);
        for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
            if (isSort) {
                setMeshTestReg(mesh, SCE_GS_SET_TEST(1, 6, alpha, 1, 0, 0, 1, 2), frame);
            } else {
                setMeshTestReg(mesh, SCE_GS_SET_TEST(1, 6, alpha, 1, 0, 0, 1, 2), frame);
            }
        }
    }
    makeTagRate();
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        if (!flagTest(mesh->m_Flag, 0)) {
            updateMeshPacketSkin(this, mesh);
        }
    }
    setModelRefTag(this, 0x80000000, frame);
    MESH *last = NULL;
    int lastPrg = 0;
    for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
        if (mesh->m_Flag & MESH::NO_DISP) {
            continue;
        }
        if (!(m_ModelFlag & MODEL_NO_FAR_MESH) && isFar != isFlag(mesh->m_pInfo->m_Flag, MESH_INFO::FAR_MESH)) {
            continue;
        }
        if (!(mesh->m_Flag & 0x200000)) {
            f32 dist = World_light_work.m_Far1;
            if (mesh->m_Flag & 0x20000) {
                dist = World_light_work.m_Far4;
            }
            if (mesh->m_Flag & 0x2) {
                dist = World_light_work.m_Far2;
            }
            if (mesh->m_Flag & 0x40000) {
                dist = World_light_work.m_Far3;
            }
            if (!m_Box.isNear(m_Mtx, dist)) {
                continue;
            }
        }
        if (!(m_ModelFlag & MODEL_NO_MATERIAL)) {
            setMeshMaterial(mesh);
        }
        if (m_ModelFlag & MODEL_EXTRA_TEX) {
            setMeshMaterial2(mesh);
        }
        int prg = getPrgNoRate(mesh);
        setMeshRefTag(mesh, prg | 0x80000000, frame);
        if (lastPrg != prg && last) {
            setMeshRefTag(last, lastPrg, frame);
        }
        last = mesh;
        lastPrg = prg;
        addOtPacket(last->m_Flag, &last->m_Gs[frame], &last->m_Gs[frame].last, no);
    }
    if (last) {
        setMeshRefTag(last, lastPrg, frame);
    }
    addOtRate(no);
    if (m_ModelFlag & MODEL_FADE) {
        u64 *p = (u64 *)Gp_alloc(0x30);
        u64 *top = p;
        ((PACKET_TAG *)p)->dma = 2;
        ((PACKET_TAG *)p)->vif[0] = VIF1_FLUSH;
        ((PACKET_TAG *)p)->vif[1] = VIF1_DIRECT | 2;
        p += 2;
        putGifTag(p, SCE_GIF_SET_TAG(1, 1, 0, 0, SCE_GIF_PACKED, 1));
        p[0] = SCE_GS_SET_FRAME(0x70, (DISPLAY_W + 63) / 64, 0, 0);
        p[1] = SCE_GS_FRAME_1;
        addOtExtra(getMeshPtr(0)->m_Flag, top, no);
        for (MESH *mesh = getMeshPtr(0); mesh; mesh = mesh->m_pNext) {
            if (mesh->m_Flag & MESH::NO_DISP) {
                continue;
            }
            if (!(m_ModelFlag & MODEL_NO_FAR_MESH) && isFar != isFlag(mesh->m_pInfo->m_Flag, MESH_INFO::FAR_MESH)) {
                continue;
            }
            addOtMeshFade(mesh, no);
        }
        p = (u64 *)Gp_alloc(0x90);
        top = p;
        ((PACKET_TAG *)p)->dma = DMA_TAG_CNT | 5;
        ((PACKET_TAG *)p)->vif[0] = VIF1_FLUSH;
        ((PACKET_TAG *)p)->vif[1] = VIF1_DIRECT | 5;
        p += 2;
        putGifTag(p, SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1));
        putPacketReg(p, SCE_GS_SET_FRAME(0x70, (DISPLAY_W + 63) / 64, 0, 0xFFFFFFFF), SCE_GS_FRAME_1);
        putPacketReg(p, SCE_GS_SET_TEX1(0, 0, 1, 5, 1, 0, -200), SCE_GS_TEX1_1);
        putPacketReg(p, SCE_GS_SET_TEST(1, 6, 0x7F, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
        putPacketReg(p, SCE_GS_SET_ALPHA(0, 1, 0, 1, 128), SCE_GS_ALPHA_1);
        ((PACKET_TAG *)p)->dma = dmaRef(m_pSkinPacket[frame], getSkinPacketQwc(m_PartsNum));
        ((PACKET_TAG *)p)->vif[0] = VIF1_NOP;
        ((PACKET_TAG *)p)->vif[1] = VIF1_NOP;
        p += 2;
        ((PACKET_TAG *)p)->dma = dmaRef(m_pMtxPacket[frame], 21);
        ((PACKET_TAG *)p)->vif[0] = VIF1_NOP;
        ((PACKET_TAG *)p)->vif[1] = VIF1_NOP;
        p += 2;
        ((PACKET_TAG *)p)->dma = 0;
        ((PACKET_TAG *)p)->vif[0] = 0;
        ((PACKET_TAG *)p)->vif[1] = 0;
        addOtPacket(getMeshPtr(0)->m_Flag, top, p, no);
    }
}
