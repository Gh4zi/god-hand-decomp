/* 96.75% with itof(): 1.0f and 10.0f are exchanged where they are loaded in front of the loop (the game: 0.1, 10, sp+0x20, 1, sp+0x10), all else is right. Without itof() 80.5%.
   Needs the constructor of cVec with four numbers, `cVec(f32 vx, f32 vy, f32 vz, f32 vw = 1.0f)`: with the one of vec.h 1.0f stays inside the loop (life 1; 88.6%).
   Excluded: 10.0f in a local in front of the loop or at the top of its body; w first; int or s16 for itof(). Next: what puts 10.0f in front of 1.0f, or takes 1.0f out in the second pass (62 to 68 instructions; ours has 81). */
/* The accessors of ITEM_SAVE that it needs stand below; itof() is process/leads/asm_conv/fpu.h. */
#define ITEM_POS_UNIT 0.1f
inline f32 itof(int x) {
    f32 r;
    __asm__ __volatile__("mtc1 %1, %0\nnop\ncvt.s.w %0, %0" : "=f"(r) : "r"(x) : "memory");
    return r;
}
static inline f32 getPosX(ITEM_SAVE &item) { return itof(item.m_Pos[0]) * ITEM_POS_UNIT; }
static inline f32 getPosY(ITEM_SAVE &item) { return itof(item.m_Pos[1]) * ITEM_POS_UNIT; }
static inline f32 getPosZ(ITEM_SAVE &item) { return itof(item.m_Pos[2]) * ITEM_POS_UNIT; }
static inline f32 getAngY(ITEM_SAVE &item) { return itof(item.m_AngY) * 2.0f * (PI / 180.0f); }

void cCoreSave::translateSaveItem(u16 roomTo, u16 roomFrom, const cMatrix &mtx) {
    if (Sys.getStage() == 0) {
        return;
    }
    if (!m_pSave) {
        return;
    }
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].getRoomNo() == roomFrom) {
            m_pSave->m_Item[i].setRoomNo(roomTo);
            cVec pos(getPosX(m_pSave->m_Item[i]), getPosY(m_pSave->m_Item[i]),
                     getPosZ(m_pSave->m_Item[i]));
            pos = mtx * pos;
            m_pSave->m_Item[i].setPosX(pos.x);
            m_pSave->m_Item[i].setPosY(pos.y);
            m_pSave->m_Item[i].setPosZ(pos.z);
        }
    }
}
