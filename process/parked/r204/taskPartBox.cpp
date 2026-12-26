/* func_00000648, r204.
   86%: one saved register too many. Next: g_EmSet and g_SceAt are addresses in $s1 and $s0 for the whole function; the places on the stack are 0x0 (63, then the name), 0x10, 0x20, 0x30, 0x40, 0x50. */
#include "../../../src/modules/r204.cpp"

/* the player comes into the part with the boxes. arg as above */
static void taskPartBox(void *arg) {
    int mode = (int)arg;
    Room()->m_Part = PART_BOX;
    cOmBase *body = objbaseArray.SearchOM("dy_30");
    if (body) {
        body->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    cOmBase *pole = objbaseArray.SearchOM("poll_31");
    if (pole) {
        pole->m_ModelFlag |= cModel::MODEL_NO_CLIP_OUT;
    }
    g_EmManage.ReleaseEmAll();
    {
        cEmWrap em(63);
        g_EmSet.setEm(em.m_No);
    }
    cEmWrap em0(10);
    cEmWrap em1(11);
    cEmWrap em2(12);
    g_EmSet.setEm(em0.m_No);
    g_EmSet.setEm(em1.m_No);
    g_EmSet.setEm(em2.m_No);
    if (g_RoomSave.m_pSave->m_Flag & ROOM_FLAG_EM) {
        cEmWrap em3(8);
        cEmWrap em4(9);
        g_EmSet.setEm(em3.m_No);
        g_EmSet.setEm(em4.m_No);
        g_SceAt.SetDisable(AT_BOX_EM);
    } else {
        g_SceAt.SetEnable(AT_BOX_EM);
        if (!em0.isDead() && !em1.isDead()) {
            g_SceAt.SetEnable(AT_BOX_EM);
        }
    }
    g_SceAt.SetDisable(AT_BOMB);
    g_SceAt.SetDisable(AT_TO_BOX);
    g_SceAt.SetDisable(AT_TO_BOX_BACK);
    g_SceAt.SetDisable(AT_TO_BOX_BACK2);
    g_SceAt.SetEnable(AT_TO_BOMB);
    g_SceAt.SetEnable(AT_TO_BOMB_BACK);
    func_00001BD8();
    char name[10];
    memset(name, 0, sizeof(name));
    for (int i = 15; i < 29; i++) {
        sprintf(name, "box_%02d", i);
        cOmBase *box = objbaseArray.SearchOM(name);
        if (box) {
            box->m_ModelFlag &= ~cModel::MODEL_NO_CLIP_OUT;
        }
    }
    displayScrollLayer(2, true);
    if (mode == 0) {
        SaveManager()->setCheckPoint(false, 0, 0);
    }
    Sce()->exit();
}
