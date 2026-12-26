/* 78%, 234 of 234 instructions. Open: the loops over the points only.
   In all four the loops over the points: the game counts the number of the point down and makes its address from it each time
   (sll 4; addu with sp + 0x30), ours has a pointer that goes down. */
/* the start of all packets here: they take the texture memory new, mix with what is there and look at the depth */
struct GP_PACKET {
    PACKET_HEAD head;    /* 0x00 */
    PACKET_REG texFlush; /* 0x20 */
    PACKET_REG alpha;    /* 0x30 */
    PACKET_REG test;     /* 0x40 */
    u64 gif;             /* 0x50 */
    u64 gifRegs;         /* 0x58 */

    void init(u32 qwc) {
        head.setDma(qwc);
        head.setGif(SCE_GIF_SET_TAG(1, 0, 0, 0, SCE_GIF_PACKED, 3), SCE_GIF_PACKED_AD * 0x111);
        texFlush.set(0xFF, SCE_GS_TEXFLUSH);
        alpha.set(SCE_GS_SET_ALPHA(0, 1, 0, 1, 0x80), SCE_GS_ALPHA_1);
        test.set(SCE_GS_SET_TEST(0, 0, 0, 0, 0, 0, 1, 2), SCE_GS_TEST_1);
    }
    void setGif(u64 tag) {
        gif = tag;
        gifRegs = SCE_GIF_PACKED_AD;
    }
};

struct GP_LINE_PACKET : public GP_PACKET {
    PACKET_REG rgbaq;  /* 0x60 */
    PACKET_REG xyz[2]; /* 0x70 */
};

struct GP_POLY3_PACKET : public GP_PACKET {
    PACKET_REG rgbaq;  /* 0x60 */
    PACKET_REG xyz[3]; /* 0x70 */
};

struct GP_POLY4_PACKET : public GP_PACKET {
    PACKET_REG rgbaq;  /* 0x60 */
    PACKET_REG xyz[4]; /* 0x70 */
};

struct GP_POLYG4_PACKET : public GP_PACKET {
    struct {
        PACKET_REG rgbaq;
        PACKET_REG xyz;
    } point[4]; /* 0x60 */
};

inline u64 getRgbaq(u32 color) {
    f32 q = 1.0f;
    return SCE_GS_SET_RGBAQ(color & 0xFF, (color >> 8) & 0xFF, (color >> 16) & 0xFF, (color >> 24) & 0xFF, *(u32 *)&q);
}

/* the place in the list of what is drawn from behind to the front */
inline int getOtNo(int z) {
    int no = ((0x400 - (z >> 8)) & 0xFFF) + 50;
    if (no >= 0x400) {
        no = 0x3FF;
    }
    return no;
}

/* from places in the world to places in the picture, both with 4 bits behind the point */
inline void getScreenPos(cMatrix &mtx, int (*point)[4], const f32 (*pos)[4], int num) {
    sceVu0CopyMatrix(mtx.m, CamWork()->m_ScreenMtx.m);
    pos += num - 1;
    for (int i = num; i != 0; i--) {
        sceVu0RotTransPers(point[i - 1], mtx.m, *pos--, 0);
    }
}

/* the places are in the picture already */
inline void setScreenPos(int (*point)[4], const f32 (*pos)[4], int num) {
    pos += num - 1;
    int i = num;
    while (i != 0) {
        sceVu0FTOI4Vector(point[i - 1], *pos--);
        i--;
        point[i][0] += (0x800 - DISPLAY_W / 2) * 16;
        point[i][1] += DISPLAY_TOP * 16;
    }
}

void *Gp_draw_poly3(const f32 (*pos)[4], u32 color, u32 isScreen, eOtType otType, u32 otNo) {
    GP_POLY3_PACKET *pPacket = (GP_POLY3_PACKET *)Gp_allocPacket(sizeof(GP_POLY3_PACKET));
    if (pPacket == NULL) {
        return NULL;
    }
    pPacket->init(9);
    cMatrix mtx;
    int point[3][4] __attribute__((aligned(16)));
    if (!isScreen) {
        getScreenPos(mtx, point, pos, 3);
    } else {
        setScreenPos(point, pos, 3);
    }
    if (point[0][0] <= 0 || point[1][0] <= 0 || point[2][0] <= 0 ||
        point[0][0] > 0xFFFF || point[1][0] > 0xFFFF || point[2][0] > 0xFFFF ||
        point[0][1] <= 0 || point[1][1] <= 0 || point[2][1] <= 0 ||
        point[0][1] > 0xFFFF || point[1][1] > 0xFFFF || point[2][1] > 0xFFFF ||
        point[0][2] <= 0 || point[1][2] <= 0 || point[2][2] <= 0) {
        return pPacket;
    }
    pPacket->setGif(SCE_GIF_SET_TAG(4, 1, 1, SCE_GS_PRIM_TRI | SCE_GS_PRIM_ABE, SCE_GIF_PACKED, 1));
    pPacket->rgbaq.set(getRgbaq(color), SCE_GS_RGBAQ);
    pPacket->xyz[0].set(SCE_GS_SET_XYZ(point[0][0], point[0][1], point[0][2] >> 4), SCE_GS_XYZ3);
    pPacket->xyz[1].set(SCE_GS_SET_XYZ(point[1][0], point[1][1], point[1][2] >> 4), SCE_GS_XYZ2);
    pPacket->xyz[2].set(SCE_GS_SET_XYZ(point[2][0], point[2][1], point[2][2] >> 4), SCE_GS_XYZ2);
    int no = getOtNo(point[0][2]);
    if (!isScreen) {
        if (no > 0) {
            OtManager.add(otType, no, pPacket);
        }
    } else {
        OtManager.add(otType, otNo, pPacket);
    }
    return pPacket;
}
