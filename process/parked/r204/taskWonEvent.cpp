/* func_000012D8, r204.
   77%, one instruction missing (an addiu). Next: when the addresses of pos and itemPos ($s0, $s2) are set. */
#include "../../../src/modules/r204.cpp"

/* all enemies are dead: a chest and the key are left */
static void taskWonEvent() {
    while (!Sce()->isEventStartOk()) {
        Sce()->sleep(1);
    }
    cEmWrap em(13);
    Room()->m_pBomb[0]->clearFire();
    Room()->m_pBomb[1]->clearFire();
    cVec pos; /* not used */
    cVec itemPos;
    pos.x = -2.2f;
    pos.y = -5.03f;
    pos.z = -5.17f;
    g_SceAt.getCenterPos(AT_BOMB, itemPos);
    Room()->m_pBomb[0]->clearFire();
    Room()->m_pBomb[1]->clearFire();
    objbaseArray.SearchOM("poll_31")->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    Event.playStartWait(45);
    em.release();
    startAllEm();
    cOmItem *item = (cOmItem *)CreateObj(OBJ_ID_ITEM_3DA, OBJ_ID_NONE);
    if (item) {
        item->Initialize();
        itemPos.y = -3.0f;
        item->setFixPos(itemPos);
        item->setScrCheck(false);
        item->setGetRangeLong(true);
        item->m_DropItem = 0x904;
    }
    bitOn(Sys.m_Flag5ec, BIT_BATTLE_END);
    cVec keyPos;
    g_SceAt.getCenterPos(AT_KEY, keyPos);
    cOmItem *key = (cOmItem *)CreateObj(OBJ_ID_ITEM_KEY, OBJ_ID_NONE);
    if (key) {
        key->Initialize();
        key->setPos(keyPos);
    }
    Sce()->exit();
}
