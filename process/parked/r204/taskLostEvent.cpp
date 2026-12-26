/* func_00001558, r204.
   77%, 3 instructions too many. Next: the loop over m_pBomb runs with a pointer (room + 4, counted down from 1): take Room() once, in a local. */
#include "../../../src/modules/r204.cpp"

/* a bomb went off: only the key is left */
static void taskLostEvent() {
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    cEmWrap em(13);
    Room()->m_pBomb[0]->clearFire();
    Room()->m_pBomb[1]->clearFire();
    cOmBase *body = objbaseArray.SearchOM("dy_30");
    cOmBase *pole = objbaseArray.SearchOM("poll_31");
    body->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    pole->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    for (int i = 0; i < cR204::BOMB_NUM; i++) {
        if (Room()->m_pBomb[i]) {
            setRno(Room()->m_pBomb[i], 3, 0, 0, 0);
        }
    }
    Event.playStartWait(46);
    bitOn(Sys.m_Flag5ec, BIT_BATTLE_END);
    em.release();
    startAllEm();
    cVec keyPos;
    g_SceAt.getCenterPos(AT_KEY, keyPos);
    cOmItem *key = (cOmItem *)CreateObj(OBJ_ID_ITEM_KEY, OBJ_ID_NONE);
    if (key) {
        key->Initialize();
        key->setPos(keyPos);
    }
    Sce()->exit();
}
