/* 78.15%, 119 of 119 instructions. Proven: no change of cbp, tex0 is copied as one u64 and tex1 as a struct of bits (sceGsTex1, still u64 in tim2.h).
   Open: the constant 4 of the first case is in $a1 and ImageType in $v0 (ours $v0, $v1), so 4 lives over more than its block; from there no is $s3, needs $s4; `num = 1` is loaded behind no + 1.
   Excluded: if / else if, default, a local for the type, seven orders of the last statements, inline functions with the type as int or const &. Next: permute.py */
void Tim2Load(u8 no, TIM2_FILEHEADER *pFile, u32 tbp, u32 cbp) {
    TIM2_PICTUREHEADER *ph = pFile->FormatId == 0 ? (TIM2_PICTUREHEADER *)((u8 *)pFile + 0x10) : (TIM2_PICTUREHEADER *)((u8 *)pFile + 0x80);
    int clutNo;
    if (cbp < CLUT_ADDR) {
        clutNo = (cbp - CLUT_ADDR) / 32;
        clutNo += ((cbp - CLUT_ADDR) % 32 - 4) / 8;
    } else {
        clutNo = (cbp - CLUT_ADDR) / 4 + 32;
    }
    for (u32 i = 0; i < pFile->Pictures; i++) {
        int start = tbp;
        tbp = Tim2LoadImage(ph, start);
        TexWork[no].clutNo = clutNo;
        clutNo = Tim2LoadClut(ph, clutNo);
        TexWork[no].used = 1;
        TexWork[no].type = TEX_WORK::TYPE_TIM2;
        TexWork[no].clutNum = 0;
        if (ph->ClutColors) {
            switch (ph->ImageType) {
            case TIM2_IDTEX4:
                TexWork[no].clutNum = (ph->ClutColors + 15) / 16;
                break;
            case TIM2_IDTEX8:
                TexWork[no].clutNum = (ph->ClutColors + 255) / 256;
                break;
            }
        }
        TexWork[no].size = tbp - start;
        TexWork[no].pImage = ph;
        TexWork[no].num = 1;
        TexWork[no].w = ph->ImageWidth;
        TexWork[no].h = ph->ImageHeight;
        *(u64 *)&TexWork[no].tex0 = *(u64 *)&ph->GsTex0;
        *(sceGsTex0 *)&TexWork[no].tex1 = *(sceGsTex0 *)&ph->GsTex1;
        no++;
        ph = (TIM2_PICTUREHEADER *)((u8 *)ph + ph->TotalSize);
    }
}
