/* 32%, 313 of 274 instructions. Open: the constant 1.0f of the colours is one register for all four, ours makes it four times: q outside of getRgbaq().
   In all four the loops over the points: the game counts the number of the point down and makes its address from it each time
   (sll 4; addu with sp + 0x30), ours has a pointer that goes down. The types and inline functions stand in Gp_draw_poly3. */
void *Gp_draw_polyG4(const f32 (*pos)[4], const u32 *color, u32 isScreen, eOtType otType, u32 otNo) {
    GP_POLYG4_PACKET *pPacket = (GP_POLYG4_PACKET *)Gp_alloc(sizeof(GP_POLYG4_PACKET));
    if (pPacket == NULL) {
        return NULL;
    }
    pPacket->init(13);
    cMatrix mtx;
    int point[4][4] __attribute__((aligned(16)));
    if (!isScreen) {
        getScreenPos(mtx, point, pos, 4);
    } else {
        setScreenPos(point, pos, 4);
    }
    pPacket->setGif(SCE_GIF_SET_TAG(8, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_IIP | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    pPacket->point[0].rgbaq.set(getRgbaq(*color++), SCE_GS_RGBAQ);
    pPacket->point[1].rgbaq.set(getRgbaq(*color++), SCE_GS_RGBAQ);
    pPacket->point[2].rgbaq.set(getRgbaq(*color++), SCE_GS_RGBAQ);
    pPacket->point[3].rgbaq.set(getRgbaq(*color++), SCE_GS_RGBAQ);
    pPacket->point[0].xyz.set(SCE_GS_SET_XYZ(point[0][0], point[0][1], point[0][2] >> 4), SCE_GS_XYZ3);
    pPacket->point[1].xyz.set(SCE_GS_SET_XYZ(point[1][0], point[1][1], point[1][2] >> 4), SCE_GS_XYZ2);
    pPacket->point[2].xyz.set(SCE_GS_SET_XYZ(point[2][0], point[2][1], point[2][2] >> 4), SCE_GS_XYZ2);
    pPacket->point[3].xyz.set(SCE_GS_SET_XYZ(point[3][0], point[3][1], point[3][2] >> 4), SCE_GS_XYZ2);
    int no = getOtNo(point[0][2]);
    if (otType == OT_TYPE_4 || otType == OT_TYPE_8) {
        OtManager.add(otType, otNo, pPacket);
    } else if (!isScreen) {
        if (no > 0) {
            OtManager.add(otType, no, pPacket);
        }
    } else {
        OtManager.add(otType, otNo, pPacket);
    }
    return pPacket;
}
