/* 94.82%, 193 of 193 instructions. Open: num and this have each other's saved register ($fp, $s7). lreg.py: num 178.6 (5 uses, length 56), this 177.8 (8 uses, length 135):
   num must live one instruction longer (57) and stay above 176. `(u16)num * 4` does it but leaves an andi. Excluded: order of the declarations, types, clutAddr as a variable, helpers for the number, the product and the two addresses, the place of num and frame. */
static inline u64 clutAddr(u64 no, u64 size) {
    return no * size;
}

void cVram::loadPack(TEX_PACK *pPack, int *pTbp, int *pCbp, int type) {
    u32 tbp = *pTbp;
    u32 cbp = *pCbp;
    TEX_PACK::TEX *pTex = pPack->tex;
    TEX_PACK::TRANS *pImage = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsImage);
    TEX_PACK::TRANS *pClut = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsClut);
    u32 num = pPack->num & ~TEX_PACK::READY;
    *pTbp += pPack->w * pPack->h / 64;
    *pCbp += num * 4;
    int frame = Sys.m_FrameNo & 1;
    for (u32 i = 0; i < num; i++) {
        sceGsTex0 tex0 = pTex->tex0;
        tex0.TBP0 += tbp;
        tex0.CBP = clutAddr(tex0.CBP, 4) + cbp;
        tex0.TCC = 1;
        m_Tex0[m_TexNum][frame].m_Data = *(u64 *)&tex0;
        m_TexNum++;
        pTex++;
    }
    if (!(pPack->num & TEX_PACK::READY)) {
        u32 base = (u32)pImage;
        for (u32 i = 0; i < pPack->imageNum; i++) {
            pImage->addr += base;
            pImage++;
        }
        base = (u32)pClut;
        for (u32 i = 0; i < pPack->clutNum; i++) {
            pClut->addr += base;
            pClut++;
        }
        pPack->num |= TEX_PACK::READY;
    }
    pImage = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsImage);
    pClut = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsClut);
    for (u32 i = 0; i < pPack->imageNum; i++) {
        sendPack(pImage, tbp, 0, type);
        m_ImageNum++;
        pImage++;
    }
    for (u32 i = 0; i < pPack->clutNum; i++) {
        sendPack(pClut, cbp, SEND_CLUT, type);
        cbp += 4;
        m_ClutNum++;
        pClut++;
    }
}
