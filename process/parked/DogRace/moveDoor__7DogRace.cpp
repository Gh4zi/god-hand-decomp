/* 76%: PI / 2 is loaded twice; the original negates the constant (`neg.s`) for the left door and counts endNum in the branch itself. Next: a local for PI / 2 in front of the loop. */
void DogRace::moveDoor() {
    for (int i = 0; i < DOG_NUM; i++) {
        int right = i * 2;
        int left = i * 2 + 1;
        u32 open = i + FLAG_DOOR_OPEN;
        u32 move = i + FLAG_DOOR_MOVE;
        if (ckFlag(move) && m_pDoor[right] && m_pDoor[left]) {
            if (!ckFlag(open)) {
                u8 endNum = 0;
                m_pDoor[right]->m_Rot.y += PI / 10.0f;
                if (m_pDoor[right]->m_Rot.y >= PI / 2.0f) {
                    m_pDoor[right]->m_Rot.y = PI / 2.0f;
                    endNum++;
                }
                m_pDoor[right]->calcParts();
                m_pDoor[left]->m_Rot.y -= PI / 10.0f;
                if (m_pDoor[left]->m_Rot.y <= -PI / 2.0f) {
                    m_pDoor[left]->m_Rot.y = -PI / 2.0f;
                    endNum++;
                }
                m_pDoor[left]->calcParts();
                if (endNum == 2) {
                    setFlag(open);
                    clearFlag(move);
                    Snd.SeCall(SE_BLK_2, 0, m_pDoor[right]->m_Rot.v, 0, 0);
                }
            } else {
                u8 endNum = 0;
                m_pDoor[right]->m_Rot.y -= PI / 10.0f;
                if (m_pDoor[right]->m_Rot.y <= 0.0f) {
                    m_pDoor[right]->m_Rot.y = 0.0f;
                    endNum++;
                }
                m_pDoor[right]->calcParts();
                m_pDoor[left]->m_Rot.y += PI / 10.0f;
                if (m_pDoor[left]->m_Rot.y >= 0.0f) {
                    m_pDoor[left]->m_Rot.y = 0.0f;
                    endNum++;
                }
                m_pDoor[left]->calcParts();
                if (endNum == 2) {
                    clearFlag(open);
                    clearFlag(move);
                }
            }
        }
    }
}
