/* The meshes of a model. */
#ifndef MESH_H
#define MESH_H

#include "types.h"
#include "cBoundingBox.h"
#include "cHeap.h"
#include "tim2.h"
#include "vec.h"

/* The data of a mesh in the file of its model.
   GUESS: the names of these types and of their members */
struct MESH_PART {
    u32 m_OfsVertex;       /* 0x00 counted from this part */
    u8 field_0x04[0x10];   /* 0x04 */
    u16 m_VertexNum;       /* 0x14 */
    u8 m_TexNo;            /* 0x16 */
};

struct MESH_DATA {
    enum {
        TEX_NONE = 0xFF /* m_TexNo of a part without a texture */
    };

    u8 field_0x00[8];    /* 0x00 */
    u16 m_Type;          /* 0x08 */
    u16 m_PartNum;       /* 0x0A */
    u8 field_0x0c[0x14]; /* 0x0C */
    u32 m_OfsPart[0];    /* 0x20 counted from the start of the data */
};

/* GUESS: these two; the game keeps the pointers in memory, as the functions of a class need them */
class cMeshPart {
public:
    cMeshPart(const MESH_PART *pPart) { m_pPart = pPart; }
    ~cMeshPart() {}
    int getVertexNum() const { return m_pPart->m_VertexNum; }
    u8 getTexNo() const { return m_pPart->m_TexNo; }
    const void *getVertex() const { return (const void *)(m_pPart->m_OfsVertex + (u32)m_pPart); }

private:
    const MESH_PART *m_pPart;
};

class cMeshData {
public:
    cMeshData(const MESH_DATA *pData) { m_pData = pData; }
    ~cMeshData() {}
    bool isFloat() const { return m_pData->m_Type >= 2; }
    u16 getType() const { return m_pData->m_Type; }
    int getPartNum() const { return m_pData->m_PartNum; }
    const MESH_PART *getPart(int no) const { return (const MESH_PART *)(m_pData->m_OfsPart[no] + (u32)m_pData); }

private:
    const MESH_DATA *m_pData;
};

/* what the file of the model says about a mesh */
struct MESH_INFO {
    /* numbers of the bits of m_Flag, from the highest one, for the pieces of the scenery (objScroll). GUESS: the names */
    enum {
        SCR_NO_DISP = 27,
        SCR_GLOW = 26,           /* a light: stands before its place, seen from the camera */
        SCR_PULSE_FAST = 25,     /* the color goes up and down 16 times as fast */
        SCR_BLINK = 24,          /* the color is only there or not */
        SCR_OT_3 = 16,           /* drawn with list 3 */
        SCR_HIDE_LIGHT = 23,     /* only there in the dark world */
        SCR_HIDE_DARK = 22,      /* not there in the dark world */
        SCR_SWING_V = 21,        /* the texture goes to and fro */
        SCR_SWING_U = 20,
        SCR_TEST_OFF = 17,       /* every point of the texture is drawn */
        SCR_ROT_TEX = 15,        /* m_ScrollU turns the texture */
        SCR_ALPHA_NO_Z = 14,
        SCR_NO_CLIP = 13,
        SCR_ENV_MAP = 12,        /* the texture follows the direction from the camera */
        SCR_800000 = 11,
        SCR_EFFECT = 10,         /* drawn after everything else with the textures of the room */
        SCR_NO_Z = 8,
        SCR_EXTRA_MESH = 7,      /* setScrollMesh */
        SCR_BILLBOARD_Y = 6,     /* turns to the camera, only around y */
        SCR_BILLBOARD = 5,
        SCR_ALPHA = 4,
        SCR_NEAR = 1,            /* always drawn with the program for near pieces */
        SCR_SORT = 0             /* MESH::SORT */
    };

    /* the numbers of 4 bits in m_Attr. GUESS: the name */
    u8 getKind() const { return m_Attr >> 32; }
    u8 getBlend() const { return m_Attr >> 36; }

    u32 m_Offset;          /* 0x00 of MESH_DATA */
    u8 field_0x04[0x4];
    u64 m_Name;            /* 0x08 eight characters */
    f32 m_Scale[3];        /* 0x10 */
    f32 m_Rot[3];          /* 0x1C */
    f32 m_Pos[3];          /* 0x28 */
    u32 m_Flag;            /* 0x34 */
    union {
        u64 m_Attr;        /* 0x38 */
        struct {
            u8 field_0x38[0x5];
            u8 m_DarkRate; /* 0x3D how much darker it gets with cScrArray::setDarkWorld */
            u16 m_ScrollU; /* 0x3E a number of 16 bits, see F16toF32 */
        };
    };
    u16 m_ScrollV; /* 0x40 */
    u8 field_0x42;
    u8 m_LayerNo;          /* 0x43 */
    f32 m_FadeFar;         /* 0x44 in tenths of an entry of the drawing list */
    u16 m_FadeNear;        /* 0x48 a number of 16 bits */
    u8 m_PulseSpeed;       /* 0x4A the color goes up and down. GUESS: the names of these two */
    u8 m_PulseWidth;       /* 0x4B */
    f32 m_RotSpeed[3];     /* 0x4C degrees for each frame */
};

/* one mesh of a model.
   GUESS: the names of this type and of its members */
struct MESH {
    enum {
        NO_DISP = 0x1,          /* in m_Flag: is not drawn */
        TEX_FIRST = 0x4,        /* in m_Flag: all parts have the first texture of the file */
        SORT = 0x4080,          /* in m_Flag, one of the two: goes into the drawing list by its distance */
        NO_TRANS = 0x2000,      /* in m_Flag: cModel::Trans leaves it out */
        VERTEX_16 = 0x1000000,  /* in m_Flag: the vertices are numbers of 16 bits, in hundredths */
        TEX_ARCHIVE = 0x2000000, /* in m_Flag: the file of textures is an archive */
        TEX_ONE = 0x4000000,    /* in m_Flag: m_pTexFile is one file with all textures */
        TEX_PACKED = 0x8000000, /* in m_Flag: m_pTexFile may be a file with several files in it */

        TEX_KEEP = 0x40000000,  /* in m_Flag2: no exchange of the textures */
        NO_SCROLL = 0x80000000  /* in m_Flag2 */
    };

    /* the packet that sets the registers of the GS */
    struct GS_PACKET {
        u8 field_0x00[0x50];
        u64 alpha; /* 0x50 */
        u8 field_0x58[0x48];
        u8 last[0x10]; /* 0xA0 the end of the list from the texture to here */
    };

    /* the packet for the vector unit */
    struct VU_PACKET {
        u8 field_0x00[0x50];
        f32 texMtx[4][4]; /* 0x50 moves the texture */
        u8 field_0x90[0x40];
    };

    struct TEX_PACKET {
        u8 field_0x00[0x20];
        union {
            u64 tex0; /* 0x20 */
            sceGsTex0 tex0Bits;
        };
    };

    struct COLOR {
        void set(f32 r, f32 g, f32 b) {
            this->r = r;
            this->g = g;
            this->b = b;
        }

        f32 r;
        f32 g;
        f32 b;
        f32 a;
    };

    MESH();
    ~MESH();
    bool setup(const MESH_DATA *pData, const void *pTexFile, u32 flag, int, cBoundingBox *pBox, cHeap *pHeap);
    u8 *setup(const MESH_DATA *pData, const void *pTexFile, u32 flag, int, cBoundingBox *pBox, u8 *pBuf); /* the packets stand in pBuf; gives the end of them */
    void setTexture(int no, const u8 *pExchange, int func); /* pExchange: another number for each texture, or NULL */
    void setTexture(int no, const void *pTexFile, int func); /* one texture for all parts */
    void setExtraTexture(int no); /* the textures of cSys::m_pExtraTex */
    void setRefTag(int no); /* the packet goes on in the packets no and no + 1 of a table; negative: in the second one only */
    void setBlend(int no); /* 0 to 7 */
    void setTexMtx(const cMatrix &mtx);
    void scrollTexture(f32 step);

    GS_PACKET m_Gs[2];          /* 0x000 one for every other frame, as all pairs here */
    VU_PACKET m_Vu[2];          /* 0x160 */
    TEX_PACKET *m_pTex[2][16];  /* 0x300 one for each part */
    u32 m_Flag;                 /* 0x380 */
    u8 field_0x384;             /* 0x384 */
    u8 m_PartNum;               /* 0x385 */
    u8 m_Type;                  /* 0x386 */
    s8 m_ClutOfs;               /* 0x387 is added to the place of the palette */
    const MESH_DATA *m_pData;   /* 0x388 */
    f32 m_ScrollU;              /* 0x38C */
    f32 m_ScrollV;              /* 0x390 */
    u8 field_0x394[0xC];        /* 0x394 */
    COLOR m_Color;              /* 0x3A0 */
    u8 field_0x3b0[0x50];       /* 0x3B0 */
    const void *m_pTexFile;     /* 0x400 */
    MESH *m_pNext;              /* 0x404 */
    void *m_pPacket;            /* 0x408 */
    u8 m_Layer;                 /* 0x40C */
    int m_Flag2;                /* 0x410 */
    MESH_INFO *m_pInfo;         /* 0x414 */

private:
    void calcBox16(const cMeshData &data, cBoundingBox *pBox);
    void calcBox(const cMeshData &data, cBoundingBox *pBox);
} __attribute__((aligned(128)));

void releaseMeshPool();
void initMeshPool(u32 num);
MESH *newMesh(); /* NULL: there is none left */
void deleteMesh(MESH *pMesh);
/* the registers TEST and ALPHA of the drawing hardware; context: 0 or 1. GUESS: the names */
void setMeshTestReg(MESH *pMesh, u64 test, int context);
void setMeshAlphaReg(MESH *pMesh, u64 alpha, int context);

#endif
