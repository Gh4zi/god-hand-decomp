/* 76.22%, same operations, 286 of 286. The second half (the tags) and everything behind GetClutAddr is right but for the registers. Proven: tex0 is a union of the bits and a u64
   that is read by shifts, PSM by an inline function with const u64 &, the size stands in front of w and h, TBP0 behind them, pReg is one variable for both loops, the flush packets are written member by member.
   Open: pTex has $s2, pImage $s3, i $s4 in the game, ours $s4, $s2, $s3; the order of the row w, h, size, clutNo (h * w: the game loads h first and shifts TW in front of w).
   Next: lreg.py; the order of the statements between TBP0 and num. Needs in the enum: VIF_FLUSH = 0x11000000, VIF_DIRECT = 0x50000000 */
static inline u64 getPsm(const u64 &tex0) { return tex0 >> 20 & 0x3F; }
/* a picture that is on its way: the register behind the giftag */
union TRANS_REG {
    struct {
        u32 src;
        u32 dbp; /* the place, and the width and kind of pixels above it */
    } f;
    struct {
        u16 sbp;
        u16 sbw;
        u16 dbp;
        u16 dbw;
    } s;
};

#define DMA_NEXT_TAG(p) ((u64)((u32)(p) & 0x0FFFFFFF) << 32 | DMA_TAG_NEXT)

static inline void setClutLoad(sceGsTex0 &tex0, int mode) {
    switch (mode) {
    case 1:
        tex0.CLD = 4;
        break;
    case 2:
        tex0.CLD = 5;
        break;
    }
}
void TexPackLoad(int no, TEX_PACK *pPack, u32 tbp, int clutNo, int option) {
    TEX_WORK *pFirst = &TexWork[no + pPack->tex[0].no];
    TEX_PACK::TRANS *pImage = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsImage);
    TEX_PACK::TRANS *pClut = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsClut);
    u32 num = pPack->num & ~TEX_PACK::READY;
    TEX_PACK::TEX *pTex = pPack->tex;
    u32 i;
    for (i = 0; i < num; i++) {
        TEX_WORK *p = &TexWork[no + pTex->no];
        p->used = 1;
        p->type = TEX_WORK::TYPE_PACK;
        union {
            u64 data;
            sceGsTex0 bits;
        } tex0;
        tex0.bits = pTex->tex0;
        if (pTex->clutNum != 0) {
            if (getPsm(tex0.data) == SCE_GS_PSMT8 || getPsm(tex0.data) == SCE_GS_PSMT4) {
                p->clutNum = pTex->clutNum;
            } else {
                p->clutNum = 0;
            }
        }
        p->size = pPack->w * pPack->h / 64;
        p->w = 1 << (tex0.data >> 26 & 0xF);
        p->h = 1 << (tex0.data >> 30 & 0xF);
        tex0.bits.TBP0 = tex0.bits.TBP0 + tbp;
        u16 clut = tex0.data >> 37;
        p->clutNo = (clut & 0x3FFF) + clutNo;
        p->num = num;
        p->pImage = pImage;
        p->pClut = pClut;
        p->pPack = pPack;
        tex0.bits.CBP = GetClutAddr(clutNo + (clut & 0x3FFF));
        setClutLoad(tex0.bits, option == 1);
        tex0.bits.TCC = 1;
        p->tex0 = tex0.bits;
        p->tex1 = pTex->tex1;
        pTex++;
    }
    if (!(pPack->num & TEX_PACK::READY)) {
        TRANS_REG *pReg;
        u8 *pBase = (u8 *)pImage;
        pFirst->image.next.tag = DMA_NEXT_TAG(pImage);
        pFirst->image.next.vif[0] = 0;
        pFirst->image.next.vif[1] = 0;
        for (i = 0; i < pPack->imageNum; i++) {
            pImage->addr += (u32)pBase;
            pImage->vif[0] = VIF_FLUSH;
            pImage->vif[1] = pImage->qwc | VIF_DIRECT;
            pReg = (TRANS_REG *)(pImage->addr + 0x10);
            pReg->f.dbp += tbp;
            pImage++;
        }
        ((DMA_TAG *)pImage)->tag = DMA_NEXT_TAG(&pFirst->image.tag);
        ((DMA_TAG *)pImage)->vif[0] = 0;
        ((DMA_TAG *)pImage)->vif[1] = 0;
        pFirst->image.tag.tag = DMA_TAG_END | 2;
        pFirst->image.tag.vif[0] = 0;
        pFirst->image.tag.vif[1] = VIF_DIRECT | 2;
        pFirst->image.giftag[0] = GIF_TAG(1, 1, 0, 1);
        pFirst->image.giftag[1] = GIF_AD;
        pFirst->image.data = 0xFF;
        pFirst->image.addr = SCE_GS_TEXFLUSH;
        pBase = (u8 *)pClut;
        pFirst->clut.next.tag = DMA_NEXT_TAG(pClut);
        pFirst->clut.next.vif[0] = 0;
        pFirst->clut.next.vif[1] = 0;
        for (i = 0; i < pPack->clutNum; i++) {
            pClut->addr += (u32)pBase;
            pClut->vif[0] = VIF_FLUSH;
            pClut->vif[1] = pClut->qwc | VIF_DIRECT;
            pReg = (TRANS_REG *)(pClut->addr + 0x10);
            pReg->s.dbp = GetClutAddr(clutNo + pReg->s.dbp);
            pClut++;
        }
        ((DMA_TAG *)pClut)->tag = DMA_NEXT_TAG(&pFirst->clut.tag);
        ((DMA_TAG *)pClut)->vif[0] = 0;
        ((DMA_TAG *)pClut)->vif[1] = 0;
        pFirst->clut.tag.tag = DMA_TAG_END | 2;
        pFirst->clut.tag.vif[0] = 0;
        pFirst->clut.tag.vif[1] = VIF_DIRECT | 2;
        pFirst->clut.giftag[0] = GIF_TAG(1, 1, 0, 1);
        pFirst->clut.giftag[1] = GIF_AD;
        pFirst->clut.data = 0xFF;
        pFirst->clut.addr = SCE_GS_TEXFLUSH;
        pPack->num |= TEX_PACK::READY;
    }
    FlushCache(0);
}
