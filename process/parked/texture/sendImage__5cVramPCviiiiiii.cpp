/* 75.19%, 129 instructions for 128. The test for 0 (beql; break 7) shows a division by pitch whose result nobody reads.
   Open: the product pitch * h lies in LO first (mult $0; mflo $a2), ours goes to $a2 at once, so one register is missing and $s0 is saved. In all other places of the
   game LO is taken when the only use of a product is a copy to another register. Excluded too: 40 forms of product, quotient and size, also through helpers with const &. Next: what stands between the product and the shift. */
int cVram::sendImage(const void *pImage, int psm, int bp, int bw, int w, int h, int flag, int type) {
    if (flag >= 0 && bitCk(Sys.m_Flag58c, cSys::FLAG58C_NO_TEX)) {
        return -1;
    }
    if (m_TransNum == TRANS_MAX) {
        return -1;
    }
    IMAGE_TRANS *p = &m_Trans[m_TransNum][Sys.m_FrameNo & 1];
    m_TransNum++;
    int pitch;
    switch (psm) {
    case SCE_GS_PSMCT32:
        pitch = w * 4;
        break;
    case SCE_GS_PSMT8:
        pitch = w;
        break;
    case SCE_GS_PSMT4:
        pitch = w / 2;
        break;
    default:
        return 0;
    }
    u32 size = pitch * h;
    u32 lines = size / pitch; /* not used */
    u32 qwc = size / 16;
    p->next.dma = DMA_TAG_NEXT | 6 | DMA_ADDR(&p->ref);
    p->next.vif[1] = VIF1_DIRECT | 6;
    p->head.bitbltbuf.data = SCE_GS_SET_BITBLTBUF(0, 0, 0, bp, bw, psm);
    p->head.trxreg.data = SCE_GS_SET_TRXREG(w, h);
    p->head.imagetag.data = SCE_GIF_SET_TAG(qwc, 1, 0, 0, SCE_GIF_IMAGE, 0);
    p->ref.dma = DMA_TAG_REF | qwc | DMA_ADDR(pImage);
    p->ref.vif[1] = VIF1_DIRECT | qwc;
    if (type == TYPE_DEFAULT || type == TYPE_3) {
        OtManager.add(OT_TYPE_1, 14, p, &p->end);
    } else if (type == TYPE_COCKPIT) {
        OtManager.add(OT_TYPE_6, 8, p, &p->end);
    } else if (type == TYPE_ALPHA) {
        OtManager.add(OT_TYPE_1, 2, p, &p->end);
    }
    return 0;
}
