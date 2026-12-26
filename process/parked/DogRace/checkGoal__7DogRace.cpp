/* 90%: the pointers to the dog ($a1) and to the end of the list ($a0) are exchanged, in the last loop also the two pointers. Next: index i for the dogs, order of the increments. */
void DogRace::checkGoal() {
    DogRaceDog *pDog[DOG_NUM];
    for (int i = 0; i < DOG_NUM; i++) {
        pDog[i] = NULL;
    }
    DogRaceDog *pNow = m_Dog;
    int num = 0;
    DogRaceDog **ppEnd = pDog;
    for (int i = 0; i < DOG_NUM; i++, pNow++) {
        if (!bitTest(pNow->m_Flag, DogRaceDog::FLAG_GOAL)) {
            cVec pos;
            pNow->getPos(pos);
            if (pos.z <= GoalZ + 0.2f) {
                *ppEnd++ = pNow;
                num++;
                bitOn(pNow->m_Flag, DogRaceDog::FLAG_GOAL);
                bitOn(pNow->m_Flag, DogRaceDog::FLAG_NO_FALL);
            }
        }
    }
    for (int i = 0; i < num - 1; i++) {
        for (int j = i + 1; j < num; j++) {
            if (pDog[i] && pDog[j]) {
                cVec pos[2];
                f32 dist[2];
                pDog[i]->getPos(pos[0]);
                pDog[j]->getPos(pos[1]);
                dist[0] = fpuAbs(GoalZ - pos[0].z);
                dist[1] = fpuAbs(GoalZ - pos[1].z);
                if (dist[0] > dist[1]) {
                    DogRaceDog *pTemp = pDog[i];
                    pDog[i] = pDog[j];
                    pDog[j] = pTemp;
                }
            }
        }
    }
    DogRaceDog **ppDog = pDog;
    for (int i = 0; i < DOG_NUM; i++) {
        if (m_pGoal[i] == NULL) {
            m_pGoal[i] = *ppDog++;
        }
    }
}
