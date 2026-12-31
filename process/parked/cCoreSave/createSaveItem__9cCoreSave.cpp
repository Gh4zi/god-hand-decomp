/* MATCH with itof() (volatile, "memory"); 85% at best without it: m_pPos is then loaded before the conversion, and the factor of the angle far too early.
   Waits only for the decision on itof() (process/leads/asm_conv_review.md). */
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

void cCoreSave::createSaveItem() {
    if (Sys.getStage() == 0) {
        return;
    }
    if (!m_pSave) {
        return;
    }
    for (u32 i = 0; i < SAVE_ITEM_NUM; i++) {
        if (m_pSave->m_Item[i].getRoomNo() != Sys.m_RoomNo) {
            continue;
        }
        cOmItem *pItem = (cOmItem *)CreateObj((eObjId)m_pSave->m_Item[i].getObjId(), OBJ_ID_NONE);
        if (!pItem) {
            continue;
        }
        pItem->m_ItemNo = m_pSave->m_Item[i].getNo();
        pItem->Initialize();
        pItem->m_DropItem = m_pSave->m_Item[i].getDropItem();
        pItem->m_pPos->x = getPosX(m_pSave->m_Item[i]);
        pItem->m_pPos->y = getPosY(m_pSave->m_Item[i]);
        pItem->m_pPos->z = getPosZ(m_pSave->m_Item[i]);
        pItem->m_Rot.y = getAngY(m_pSave->m_Item[i]);
        pItem->m_ItemFlag = m_pSave->m_Item[i].m_Flag;
    }
}
