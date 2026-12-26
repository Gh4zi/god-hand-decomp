/* 99.2%: at the end the address of rot is made before that of m_Rot in the game, ours the other way round. Excluded: pointer, reference and part in a local. */
void cOl40::moveShake() {
    if (getParts(PARTS_BODY)) {
        cVec pos = getParts(PARTS_BODY)->getLocalTranslation();
        cVec rot = getParts(PARTS_BODY)->m_Rot;
        pos.y = m_BodyPos.y + m_ShakeHeight * capVu0Sin(m_ShakeAng);
        rot.x = m_BodyRot.x + m_ShakeRotX * capVu0Sin(m_ShakeAng);
        rot.z = m_BodyRot.z + m_ShakeRotZ * capVu0Sin(m_ShakeAng);
        m_ShakeAng = Adjust_theta(m_ShakeAng + PI / 4.0f);
        m_ShakeHeight *= 0.9f;
        m_ShakeRotX *= 0.9f;
        m_ShakeRotZ *= 0.9f;
        *getParts(PARTS_BODY)->m_pLocalPos = pos;
        getParts(PARTS_BODY)->m_Rot = rot;
    }
}
