/* 12.79%, 172 of 167 instructions, two tries. The game copies the registers one by one (lq, sq), not as a whole.
   Open: pPacket and pRegs share registers with the constants ($s4 = pPack, $s3 = pClut, $t9 = pRegs, $t8 = pPacket): ours has pPacket in $t9.
   Look at the order of the copies against the tag, bitblt.dst and the addresses first. */
/* a method of GP_TRANS: */
    void copy(const GP_TRANS_REGS *pRegs) {
        regs.gif = pRegs->gif;
        regs.bitblt = pRegs->bitblt;
        regs.trxPos = pRegs->trxPos;
        regs.trxReg = pRegs->trxReg;
        regs.trxDir = pRegs->trxDir;
        regs.imageGif = pRegs->imageGif;
    }

void setTexPack(GP_TEX_PACKET *pPacket, u32 *pTex, u32 tbp, u32 cbp, sceGsTex0 *pTex0) {
    TEX_PACK *pPack = (TEX_PACK *)pTex;
    TEX_PACK::TRANS *pImage = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsImage);
    TEX_PACK::TRANS *pClut = (TEX_PACK::TRANS *)((u8 *)pPack + pPack->ofsClut);
    if (pPack->num >= 0) {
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
    GP_TRANS_REGS *pRegs = (GP_TRANS_REGS *)pImage->addr;
    pPacket->image.setTag();
    pPacket->image.copy(pRegs);
    pPacket->image.regs.gif.data = SCE_GIF_SET_TAG(4, 0, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->image.regs.bitblt.dst += tbp;
    pPacket->image.setImage(pRegs + 1, pRegs->imageGif.data & 0x7FFF);
    pPacket->image.setFlush(VIF1_NOP);
    pRegs = (GP_TRANS_REGS *)pClut->addr;
    pPacket->clut.setTag();
    pPacket->clut.copy(pRegs);
    pPacket->clut.regs.gif.data = SCE_GIF_SET_TAG(4, 1, 0, 0, SCE_GIF_PACKED, 1);
    pPacket->clut.regs.bitblt.dst = cbp;
    pPacket->clut.setImage(pRegs + 1, pRegs->imageGif.data & 0x7FFF);
    pPacket->clut.setFlush(VIF1_NOP);
    *pTex0 = pPack->tex[0].tex0;
}
