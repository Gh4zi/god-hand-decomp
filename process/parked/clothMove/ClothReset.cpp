/* 88%, 95 for 94 instructions, everything but two places. Includes: cObj.h, emCloth.h, mtx.h.
   1. The number of the joint: the game reads it again in both arms of the test of m_ppParts into $v1 and multiplies that; ours copies it to $a2.
      Tried: ?:, the test turned round, an inline by value and by reference, `parts[0]`, a local for the number, a local for m_ppParts.
   2. m_Speed = 0: the game stores x at 0x30, takes the address 0x30, then z, then y. set() and a reference give one instruction fewer and a smaller frame (0xC0,
      the game has 0xD0). Next idea: a constructor or an operator of cVec, or a function that both ClothInit and this one use. */
void ClothReset(cObj *obj, CLOTH_INFO *cloth, PEN_INFO *pen) {
    const u8 *parts = cloth->m_pParts;
    for (u32 i = 0; i < cloth->m_Num; i++, parts++) {
        cParts *pParts;
        if (cloth->m_ppParts) {
            pParts = cloth->m_ppParts[*parts];
        } else {
            pParts = obj->getParts(*parts);
        }
        PEN_INFO *p = &pen[*parts];
        p->m_Pos = pParts->m_Mtx * p->field_0x00;
        p->m_PosOld = p->m_Pos;
        p->m_Speed.x = 0.0f;
        p->m_Speed.y = 0.0f;
        p->m_Speed.z = 0.0f;
    }
}
