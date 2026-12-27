/* 98.36%, one instruction: m_Rot.y is loaded again for Adjust_theta (lwc1 $f12, 0x104 in the delay slot), ours has mov.s from the sum. Excluded: v[1], a = a + b.
   Also excluded: an inline function that adds to the angle with a reference (f32 & or const f32 & for the second), a pointer to the angle, a reference to m_Rot.
   Next idea: what stands between the sum and the call (another store that may touch m_Rot.y). */
void cOm59::moveParent() {
    if (m_pParent) {
        if (m_ParentPartsNo >= 0) {
            cParts *pParts = m_pParent->getParts(m_ParentPartsNo);
            if (pParts) {
                *m_pPos = pParts->getWorldTranslation();
                m_Rot = pParts->m_Rot;
            }
            *m_pPos += m_ParentPos;
        } else {
            *m_pPos = m_pParent->getWorldTranslation();
            *m_pPos += m_ParentPos;
            m_Rot = m_pParent->m_Rot;
        }
        m_Rot.y += m_ParentRot.y;
        m_Rot.y = Adjust_theta(m_Rot.y);
        if (m_pParent->m_ModelFlag & MODEL_NO_CLIP_OUT) {
            m_ModelFlag |= MODEL_NO_CLIP_OUT;
        } else {
            m_ModelFlag &= ~MODEL_NO_CLIP_OUT;
            m_Color.w = m_pParent->m_Color.w;
            if (m_pParent->m_ModelFlag & MODEL_FADE) {
                m_ModelFlag |= MODEL_FADE;
            } else {
                m_ModelFlag &= ~MODEL_FADE;
            }
        }
    }
}
