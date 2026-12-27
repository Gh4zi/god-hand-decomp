/* 97.22%: only `lhu` of the number of joints stands in front of the store of modelData to the stack, in the game behind it, with $v0 and $v1 swapped by it.
   Excluded: the number through a local (u8, int), from data itself, pLast in front of it, modelData made with `=`. Next: another width of m_JointNum or of what getJointNum gives. */
int cModel::createParts(const MODEL_DATA *data) {
    cModelData modelData(data);
    m_PartsNum = modelData.getJointNum();
    cParts *pLast = this;
    for (int i = 0; i < m_PartsNum; i++) {
        cParts *p = newParts();
        if (!p) {
            return 0;
        }
        pLast->m_pNext = p;
        const JOINT *joint = modelData.getJoint(i);
        *p->m_pLocalPos = cVec(joint->m_Pos[0], joint->m_Pos[1], joint->m_Pos[2]);
        if (joint->m_ParentNo < 0) {
            p->m_pParentParts = this;
        } else {
            p->m_pParentParts = searchParts(joint->m_ParentNo);
        }
        pLast = pLast->m_pNext;
    }
    for (int i = 0; i < m_PartsNum; i++) {
        cParts *p = searchParts(i);
        const JOINT *joint = modelData.getJoint(i);
        if (joint->m_PairNo < 0) {
            p->m_pLinked = p;
        } else {
            p->m_pLinked = searchParts(joint->m_PairNo);
        }
    }
    /* the pose of the data file, at the origin */
    cVec pos = getLocalTranslation();
    *m_pLocalPos = cVec();
    calcParts();
    cParts *p = m_pNext;
    for (int i = 0; i < m_PartsNum; i++) {
        cMatrix inv;
        MtxInverse(inv, p->m_Mtx);
        p->m_InvBasePos.x = inv.m[3][0];
        p->m_InvBasePos.y = inv.m[3][1];
        p->m_InvBasePos.z = inv.m[3][2];
        p = p->m_pNext;
    }
    *m_pLocalPos = pos;
    return 1;
}
