/* 63.8%, 94 for 94 instructions. set() for the speed is right. Left: the game reads *parts again behind the if, ours takes the value of the two arms along ($a2),
   from this one saved register fewer and a frame of 0xC0 for 0xD0. getParts called directly gives the right places of the temporaries, an inline function around both arms does not. */
/* the head, the types and the static vector: src/clothMove.cpp */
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
        p->m_Pos = pParts->m_Mtx * p->m_Ofs;
        p->m_PosOld = p->m_Pos;
        p->m_Speed.set(0.0f, 0.0f, 0.0f);
    }
}
