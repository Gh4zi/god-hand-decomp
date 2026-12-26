/* 61.9 to 63.5%, 63 instructions, 61 in the game. mtx and eye are right. For the last call the game loads m_Up, then dir, and builds dir at sp+0x30 and up at sp+0x40, each with w = 1;
   ours builds up first. Excluded: two locals, sceVu0FVECTOR with values, inline functions with references or six numbers */
void cCamera::updateView() {
    cVec eye(m_Pos.x, m_Pos.y, m_Pos.z);
    eye *= m_ParentMtx;
    cVec target;
    sceVu0ApplyMatrix(target, m_ParentMtx, m_Target);
    cVec dir = target - m_Pos;
    sceVu0CameraMatrix(m_ViewMtx, eye, cVec(dir.x, dir.y, dir.z), cVec(m_Up.x, m_Up.y, m_Up.z));
}
