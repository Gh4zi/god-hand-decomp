/* 98.8%, only order: `lbu` of m_LayerNo stands in the delay slot of `jal newMesh`, behind `ori` of the flag; here it comes before the call and `ori` fills the slot.
   Excluded: layer as u8, u32, int; read before the flag, behind it, behind the declaration of mesh; the flag with if and with ?:. Next idea: what the four words at 0x0($sp) are (list). */
void createScroll(const MESH_INFO *pInfo, const MESH_DATA *pData, int no, u8 isTexArchive) {
    objScroll *scr = dynamic_cast<objScroll *>(CreateObj(OBJ_ID_SCROLL, OBJ_ID_NONE));
    const MESH_DATA *list[4]; /* not used */
    list[0] = pData;
    u32 flag = isTexArchive ? MESH::TEX_ARCHIVE : 0;
    flag |= 0x1000;
    u8 layer = pInfo->m_LayerNo;
    MESH *mesh = newMesh();
    flag |= 0x1000000;
    cBoundingBox box;
    mesh->setup(pData, 0, flag, 1, &box, (cHeap *)0);
    scr->addMesh(mesh, box);
    mesh->m_pInfo = (MESH_INFO *)pInfo;
    scr->m_pInfo = pInfo;
    if (Sys.m_pExtraTex) {
        scr->m_ModelFlag |= 0x400000 | cModel::MODEL_NO_MATERIAL;
    }
    if (scr->m_pInfo->m_Flag & 0x400000) {
        addScrollMesh(pData, 0);
    }
    scr->field_0x2f8 = no;
    scr->field_0x2fd = layer;
    scr->m_ModelFlag |= cModel::MODEL_NO_SCREEN;
    scr->m_Scale = cVec(pInfo->m_Scale[0], pInfo->m_Scale[1], pInfo->m_Scale[2]);
    scr->m_Rot = cVec(pInfo->m_Rot[0], pInfo->m_Rot[1], pInfo->m_Rot[2]);
    *scr->m_pPos = cVec(pInfo->m_Pos[0], pInfo->m_Pos[1], pInfo->m_Pos[2]);
    Adjust_theta_vec(scr->m_Rot);
    scr->makePacketScr();
    scr->Initialize();
    scr->calcParts();
    if (scr->m_ScrollFlag[0] & 0x20000000) {
        scrMoveArray.push_back(scr);
    }
}
