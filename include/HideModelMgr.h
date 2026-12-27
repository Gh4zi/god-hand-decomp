/* The models that are not shown because they stand between the camera and the player. */
#ifndef HIDEMODELMGR_H
#define HIDEMODELMGR_H

class cObj;
class cVec;

/* GUESS: the names of the members and of the functions that have none on the disc */
class HideModelMgr {
public:
    enum { MODEL_MAX = 32 };

    HideModelMgr() {}
    void roomInit();
    void move();
    bool add(cObj *pObj); /* false: the list is full */
    void ResetHiddenModels();
    void showListed(); /* the same for the scenery in the list, and for all objects */
    void ClearHiddenModelList();
    bool isHidden(cObj *pObj);
    bool isHitHidden(const cVec &from, const cVec &to); /* false: only hidden scenery stands between the two */

    cObj *m_pModel[MODEL_MAX]; /* 0x00 */

    static HideModelMgr g_Singleton;
};

#endif
