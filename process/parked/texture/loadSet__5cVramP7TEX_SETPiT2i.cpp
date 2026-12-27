/* 88.44%, 199 of 199 instructions. Open: the address of a picture. The game has ofs[0] + pSet in $v0 and num * 0x40 in $s0, ours ofs[0] and the sum in $s0;
   in the loop i * 4 + pOfs in place of pOfs + i * 4. Excluded: ten forms of the sum. Next: getPicture() as an inline function that is used here too. */
void cVram::loadSet(TEX_SET *pSet, int *pTbp, int *pCbp, int type) {
    u32 *pOfs = pSet->ofs;
    int num = pSet->num;
    u8 *pImage = (u8 *)(pOfs[0] + (u32)pSet) + num * 0x40;
    int tbp = *pTbp;
    int cbp = *pCbp;
    sendImage32(pImage, SCE_GS_PSMT4, tbp, 2, 128, (pSet->imageSize >> 13) << 7, 0, type);
    m_ImageNum++;
    u8 *pClut = pImage + pSet->imageSize;
    u8 i = 0;
    u8 rest = num;
    do {
        static const int psmtbl[] = { SCE_GS_PSMCT16, SCE_GS_PSMCT24, SCE_GS_PSMCT32, SCE_GS_PSMT4, SCE_GS_PSMT8 };
        TIM2_PICTUREHEADER *ph = (TIM2_PICTUREHEADER *)(pOfs[i] + (u32)pSet + sizeof(TIM2_FILEHEADER));
        int psm = psmtbl[ph->ImageType - 1];
        ph->GsTex0.PSM = psm;
        sceGsTex0 tex0 = ph->GsTex0;
        int tbw = Tim2CalcBufWidth(psm, ph->ImageWidth);
        tex0.TBP0 = tbp;
        tex0.TBW = tbw;
        tex0.TCC = 1;
        tex0.CPSM = 0;
        tex0.CSM = 0;
        tex0.CSA = 0;
        tex0.CLD = 1;
        tex0.CBP = cbp;
        u8 *pData = pClut;
        pClut += ph->ClutSize;
        if (ph->ImageType == TIM2_IDTEX8) {
            sendImage(pData, SCE_GS_PSMCT32, cbp, 1, 16, 16, 0, type);
        } else {
            sendImage(pData, SCE_GS_PSMCT32, cbp, 1, 8, 8, 0, type);
        }
        m_ClutNum++;
        cbp += 4;
        m_Tex0[m_TexNum][Sys.m_FrameNo & 1].m_Data = *(u64 *)&tex0;
        m_TexNum++;
        tbp += ph->ImageSize / 256;
        i++;
        rest--;
    } while (rest != 0);
    *pTbp = tbp;
    *pCbp = cbp;
}
