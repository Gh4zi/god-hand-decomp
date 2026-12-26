/* 53%, 231 of 229 instructions. Open: the four parts of the colour are taken apart in front of the loops in both arms.
   In all four the loops over the points: the game counts the number of the point down and makes its address from it each time
   (sll 4; addu with sp + 0x30), ours has a pointer that goes down. The types and inline functions stand in Gp_draw_poly3. */
void *Gp_draw_line(const f32 (*pos)[4], u32 color, u32 isScreen, eOtType otType, u32 otNo, const GP_INFO *info) {
    GP_LINE_PACKET *pPacket = (GP_LINE_PACKET *)Gp_allocPacket(sizeof(GP_LINE_PACKET));
    if (pPacket == NULL) {
        return NULL;
    }
    pPacket->init(8);
    cMatrix mtx;
    int point[2][4] __attribute__((aligned(16)));
    if (!isScreen) {
        getScreenPos(mtx, point, pos, 2);
    } else {
        setScreenPos(point, pos, 2);
    }
    pPacket->setGif(SCE_GIF_SET_TAG(3, 1, 1, SCE_GS_PRIM_LINE | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    pPacket->rgbaq.set(getRgbaq(color), SCE_GS_RGBAQ);
    int no = getOtNo(point[0][2]);
    if (point[0][0] <= 0 || point[1][0] <= 0 ||
        point[0][0] > 0xFFFF || point[1][0] > 0xFFFF ||
        point[0][1] <= 0 || point[1][1] <= 0 ||
        point[0][1] > 0xFFFF || point[1][1] > 0xFFFF) {
        return pPacket;
    }
    pPacket->xyz[0].set(SCE_GS_SET_XYZ(point[0][0], point[0][1], point[0][2] >> 4), SCE_GS_XYZ3);
    pPacket->xyz[1].set(SCE_GS_SET_XYZ(point[1][0], point[1][1], point[1][2] >> 4), SCE_GS_XYZ2);
    if (info != NULL && info->m_Flag & GP_INFO::TEST) {
        pPacket->test.data = info->m_Test;
    }
    if (otType == OT_TYPE_4 || otType == OT_TYPE_8) {
        OtManager.add(otType, otNo, pPacket);
    } else if (no > 0) {
        OtManager.add(otType, no, pPacket);
    }
    return pPacket;
}
