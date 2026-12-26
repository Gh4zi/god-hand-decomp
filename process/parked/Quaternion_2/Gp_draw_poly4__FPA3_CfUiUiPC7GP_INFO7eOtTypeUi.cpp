/* 65%, 282 of 284 instructions. Open: the test isWorld is made by andi each time (xori once, in front of the head of the packet).
   In all four the loops over the points: the game counts the number of the point down and makes its address from it each time
   (sll 4; addu with sp + 0x30), ours has a pointer that goes down. The types and inline functions stand in Gp_draw_poly3. */
GP_POLY4_WORK *Gp_draw_poly4(const f32 (*pos)[4], u32 color, u32 num, const GP_INFO *info, eOtType otType, u32 otNo) {
    GP_POLY4_PACKET *pPacket = (GP_POLY4_PACKET *)Gp_alloc(sizeof(GP_POLY4_PACKET));
    if (pPacket == NULL) {
        return NULL;
    }
    pPacket->init(10);
    cMatrix mtx;
    int point[4][4] __attribute__((aligned(16)));
    bool isWorld = isFlagClear(num, 1);
    if (isWorld) {
        getScreenPos(mtx, point, pos, 4);
        if (point[0][0] <= 0 || point[1][0] <= 0 || point[2][0] <= 0 || point[3][0] <= 0 ||
            point[0][0] > 0xFFFF || point[1][0] > 0xFFFF || point[2][0] > 0xFFFF || point[3][0] > 0xFFFF ||
            point[0][1] <= 0 || point[1][1] <= 0 || point[2][1] <= 0 || point[3][1] <= 0 ||
            point[0][1] > 0xFFFF || point[1][1] > 0xFFFF || point[2][1] > 0xFFFF || point[3][1] > 0xFFFF ||
            point[0][2] <= 0 || point[1][2] <= 0 || point[2][2] <= 0 || point[3][2] <= 0) {
            return (GP_POLY4_WORK *)pPacket;
        }
    } else {
        setScreenPos(point, pos, 4);
    }
    pPacket->setGif(SCE_GIF_SET_TAG(5, 1, 1, SCE_GS_PRIM_TRISTRIP | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    pPacket->rgbaq.set(getRgbaq(color), SCE_GS_RGBAQ);
    pPacket->xyz[0].set(SCE_GS_SET_XYZ(point[0][0], point[0][1], point[0][2] >> 4), SCE_GS_XYZ3);
    pPacket->xyz[1].set(SCE_GS_SET_XYZ(point[1][0], point[1][1], point[1][2] >> 4), SCE_GS_XYZ2);
    pPacket->xyz[2].set(SCE_GS_SET_XYZ(point[2][0], point[2][1], point[2][2] >> 4), SCE_GS_XYZ2);
    pPacket->xyz[3].set(SCE_GS_SET_XYZ(point[3][0], point[3][1], point[3][2] >> 4), SCE_GS_XYZ2);
    int no = getOtNo(point[0][2]);
    if (info != NULL) {
        if (info->m_Flag & GP_INFO::TEST) {
            pPacket->test.data = info->m_Test;
        }
        if (info->m_Flag & GP_INFO::ALPHA) {
            pPacket->alpha.data = info->m_Alpha;
        }
    }
    if ((int)num >= 0) {
        if (isWorld) {
            if (no > 0) {
                OtManager.add(otType, otType == OT_TYPE_2 ? no : otNo, pPacket);
            }
        } else {
            OtManager.add(otType, otNo, pPacket);
        }
    }
    return (GP_POLY4_WORK *)pPacket;
}
