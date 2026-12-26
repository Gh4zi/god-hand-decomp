/* 71.9%, 430 for 456 instructions, flow right. Found: pOther is ONE variable for child, parent and the four links (otherwise the range test of getParts goes away).
   Stuck: the game loads 0xFF again at each comparison, ours moves it out of the loop; the game copies the number of the child to $v1 and compares the parent with it.
   Tried: the numbers as u32, int, u8 locals. Next idea: no locals, the list written out each time (cloth->m_pChild[i]); the address of the temporary of the matrix product stays in 0x44($sp). */
/* the head, the types and the static vector: src/clothMove.cpp */
void ClothInit(cObj *obj, CLOTH_INFO *cloth, PEN_INFO *pen, f32 length, f32 radius) {
    cVec ofs;
    if (!cloth->m_Num) {
        return;
    }
    for (u32 i = 0; i < cloth->m_Num; i++) {
        u8 no = cloth->m_pParts[i];
        if (no == 0xFF) {
            continue;
        }
        cParts *pParts = obj->getParts(no);
        cParts *pOther;
        PEN_INFO *p = &pen[no];
        p->m_LinkLength[0] = 0.0f;
        p->m_LinkLength[1] = 0.0f;
        p->m_LinkLength[2] = 0.0f;
        p->m_LinkLength[3] = 0.0f;
        p->m_Length[0] = 0.0f;
        p->m_Length[1] = 0.0f;
        p->m_Length[2] = 0.0f;
        p->m_Length[3] = 0.0f;
        p->m_Length[4] = 0.0f;
        p->m_Length[5] = 0.0f;
        p->m_Radius = radius;
        p->m_IsHit = 0;
        p->m_Fix = 0;
        u8 child = cloth->m_pChild[i];
        if (child == 0xFF) {
            u8 parent = cloth->m_pParent[i];
            if (parent == 0xFF) {
                p->m_Length[0] = length;
                p->m_Ofs.set(0.0f, -length, 0.0f);
                p->m_Dir.set(0.0f, -1.0f, 0.0f);
                p->m_Pos = pParts->m_Mtx * p->m_Ofs;
            } else {
                pOther = obj->getParts(parent);
                PEN_INFO *pPenParent = &pen[parent];
                p->m_Length[0] = pPenParent->m_Length[0];
                p->m_Ofs = pPenParent->m_Ofs;
                p->m_Dir = pPenParent->m_Dir;
                p->m_Pos = *pParts->m_pPos;
                capVu0ApplyMatrixXYZ(ofs, obj->m_Mtx, p->m_Ofs);
                p->m_Pos += ofs;
            }
        } else {
            pOther = obj->getParts(child);
            p->m_Pos = *pOther->m_pPos;
            p->m_Length[0] = sqrtf((*pParts->m_pPos - *pOther->m_pPos).magnitudeSq());
            p->m_Ofs = *pOther->m_pPos - *pParts->m_pPos;
            p->m_Dir = p->m_Ofs.normalize();
        }
        p->m_Speed.set(0.0f, 0.0f, 0.0f);
    }
    for (u32 i = 0; i < cloth->m_Num; i++) {
        u8 no = cloth->m_pParts[i];
        if (no == 0xFF) {
            continue;
        }
        cParts *pParts = obj->getParts(no);
        cParts *pOther;
        PEN_INFO *p = &pen[no];
        if (cloth->m_pLink[0]) {
            u8 link = cloth->m_pLink[0][i];
            if (link < 0xFF) {
                pOther = obj->getParts(link);
                p->m_LinkLength[0] = sqrtf((p->m_Pos - pen[link].m_Pos).magnitudeSq()) * 0.5f;
            }
        }
        if (cloth->m_pLink[1]) {
            u8 link = cloth->m_pLink[1][i];
            if (link < 0xFF) {
                pOther = obj->getParts(link);
                p->m_LinkLength[1] = sqrtf((p->m_Pos - pen[link].m_Pos).magnitudeSq()) * 0.5f;
            }
        }
        if (cloth->m_pLink[2]) {
            u8 link = cloth->m_pLink[2][i];
            if (link < 0xFF) {
                pOther = obj->getParts(link);
                p->m_LinkLength[2] = sqrtf((p->m_Pos - pen[link].m_Pos).magnitudeSq()) * 0.5f;
            }
        }
        if (cloth->m_pLink[3]) {
            u8 link = cloth->m_pLink[3][i];
            if (link < 0xFF) {
                pOther = obj->getParts(link);
                p->m_LinkLength[3] = sqrtf((p->m_Pos - pen[link].m_Pos).magnitudeSq()) * 0.5f;
            }
        }
    }
}

