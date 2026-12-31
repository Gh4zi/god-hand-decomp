/* 92.6%, 497 instructions for 498; order, branches and frame are right. Two things are open:
   1. The second loop: the game takes 1.0f and 0.0f out of it ($f21, $f23), ours leaves them in. tools/loops.py: the loop has 68 instructions in the second run and both constants have life 1,
      so the loop has to be a few instructions shorter (0x800 and the addresses of DISPLAY_W.. must stay in). Excluded: q or the depth as a local, `if (..) left++`, `* 16`, do while, pointer to g_EspCornerQ[i], MtxApply.
   2. m_Flag is loaded again for the test of FLAG_BIT_200, behind the stores to `size`; ours keeps the value of the two tests before it. Excluded: checkFlag, size as sceVu0FVECTOR, a local for the test. */
/* Needs in espWork.cpp: cCamera.h, display.h, fpu.h, gp.h, mtx.h, texture.h, the texts below. */
/* set in front of each use */

extern sceVu0FVECTOR s_Center;
extern sceVu0FVECTOR s_Origin;
extern sceVu0FVECTOR s_Place[4];
extern sceVu0IVECTOR s_Corner[4]; /* the place of each corner on the screen */

int espBase::calcCorner(sceVu0IVECTOR *pCorner) {
    int z;
    f32 offset;
    cMatrix mtx;
    MtxCopy(mtx, CamWork()->m_ProjMtx);
    if (checkFlag(FLAG_CAMERA_ROT) && checkFlag(FLAG_KEEP_ROT) && checkFlag(FLAG_FACE_CAMERA)) {
        cMatrix local;
        cMatrix view;
        MtxCopy(view, CamWork()->m_ViewMtx);
        cVec pos = getWorldTranslation();
        pos *= view;
        MtxCopy(local, getLocalMatrix());
        MtxSetTrans(local, pos);
        MtxMultiply(mtx, mtx, local);
    } else if (m_Flag & FLAG_KEEP_ROT) {
        cMatrix local;
        cMatrix world;
        cMatrix view;
        MtxCopy(view, CamWork()->m_ViewMtx);
        cVec pos = getWorldTranslation();
        pos *= view;
        MtxCopy(world, getLocalMatrix());
        cVec rot = CamWork()->m_Rot;
        rot.y = 0.0f;
        MtxMulRotVec(local, world, rot, 4);
        MtxSetTrans(local, pos);
        MtxMultiply(mtx, mtx, local);
    } else {
        cMatrix world;
        cMatrix screen;
        MtxCopy(world, getWorldMatrix());
        MtxCopy(screen, CamWork()->m_ScreenMtx);
        MtxMultiply(mtx, screen, world);
    }
    offset = 0.0f;
    if (m_DepthOffset != 0.0f) {
        cVec pos = getWorldTranslation();
        int isOut = calcDepthOffset(mtx, pos, m_DepthOffset, &z, &offset);
        if (isOut) {
            return isOut;
        }
    } else {
        int isOut = calcDepth(mtx, &z);
        if (isOut) {
            return isOut;
        }
    }
    f32 pivotX = m_PivotX;
    f32 pivotY = m_PivotY;
    if (m_Flag & FLAG_FLIP_S) {
        pivotX = 1.0f - pivotX;
    }
    if (m_Flag & FLAG_FLIP_T) {
        pivotY = 1.0f - pivotY;
    }
    cVec size(m_WidthRate, 1.0f, 0.0f);
    if (m_Flag & FLAG_BIT_200) {
        s_Origin[0] = 0.0f;
        s_Origin[1] = 0.0f;
        s_Origin[2] = 0.0f;
        s_Origin[3] = 1.0f;
        sceVu0ApplyMatrix(s_Center, mtx, s_Origin);
        g_EspCornerQ[0] = g_EspCornerQ[1] = g_EspCornerQ[2] = g_EspCornerQ[3] = 1.0f / s_Center[3];
        sceVu0DivVector(s_Center, s_Center, s_Center[3]);
        cVec scale = getLocalScale();
        f32 left_ = -(scale.x * pivotX);
        f32 top_ = -(scale.y * pivotY);
        f32 right_ = -(-scale.x * (1.0f - pivotX));
        f32 bottom_ = -(-scale.y * (1.0f - pivotY));
        s_Place[0][0] = left_;
        s_Place[0][1] = top_;
        s_Place[0][2] = 0.0f;
        s_Place[0][3] = 1.0f;
        s_Place[1][0] = right_;
        s_Place[1][1] = top_;
        s_Place[1][2] = 0.0f;
        s_Place[1][3] = 1.0f;
        s_Place[2][0] = left_;
        s_Place[2][1] = bottom_;
        s_Place[2][2] = 0.0f;
        s_Place[2][3] = 1.0f;
        s_Place[3][0] = right_;
        s_Place[3][1] = bottom_;
        s_Place[3][2] = 0.0f;
        s_Place[3][3] = 1.0f;
        cMatrix rotMtx;
        cVec rot = getLocalRotation();
        MtxInitRotVec(rotMtx, rot, 0);
        sceVu0ApplyMatrix(s_Place[0], rotMtx, s_Place[0]);
        sceVu0ApplyMatrix(s_Place[1], rotMtx, s_Place[1]);
        sceVu0ApplyMatrix(s_Place[2], rotMtx, s_Place[2]);
        sceVu0ApplyMatrix(s_Place[3], rotMtx, s_Place[3]);
        sceVu0AddVector(s_Place[0], s_Place[0], s_Center);
        sceVu0AddVector(s_Place[1], s_Place[1], s_Center);
        sceVu0AddVector(s_Place[2], s_Place[2], s_Center);
        sceVu0AddVector(s_Place[3], s_Place[3], s_Center);
        sceVu0FTOI4Vector(pCorner[0], s_Place[0]);
        sceVu0FTOI4Vector(pCorner[1], s_Place[1]);
        sceVu0FTOI4Vector(pCorner[2], s_Place[2]);
        sceVu0FTOI4Vector(pCorner[3], s_Place[3]);
        if (m_DepthOffset != 0.0f) {
            int add = (int)offset;
            pCorner[0][2] += add;
            pCorner[1][2] += add;
            pCorner[2][2] += add;
            pCorner[3][2] += add;
        }
        int left = 0;
        int right = 0;
        int top = 0;
        int bottom = 0;
        for (int i = 0; i < 4; i++) {
            if (pCorner[i][2] < 0) {
                return -1;
            }
            int x = pCorner[i][0];
            int y = pCorner[i][1];
            if (x < 0xA0 || x > 0xFF60) {
                return -1;
            }
            if (y < 0xA0 || y > 0xFF60) {
                return -1;
            }
            left += x < (0x800 - DISPLAY_W / 2) << 4;
            right += x > (0x800 - DISPLAY_W / 2 + DISPLAY_W) << 4;
            top += y < DISPLAY_TOP << 4;
            bottom += y > (DISPLAY_TOP + DISPLAY_H) << 4;
        }
        if (left == 4 || right == 4 || top == 4 || bottom == 4) {
            return -1;
        }
    } else {
        f32 left_ = size.x * pivotX;
        f32 top_ = size.y * pivotY;
        f32 right_ = -size.x * (1.0f - pivotX);
        f32 bottom_ = -size.y * (1.0f - pivotY);
        sceVu0FVECTOR place[4];
        place[0][0] = left_;
        place[0][1] = top_;
        place[0][2] = 0.0f;
        place[0][3] = 1.0f;
        place[1][0] = right_;
        place[1][1] = top_;
        place[1][2] = 0.0f;
        place[1][3] = 1.0f;
        place[2][0] = left_;
        place[2][1] = bottom_;
        place[2][2] = 0.0f;
        place[2][3] = 1.0f;
        place[3][0] = right_;
        place[3][1] = bottom_;
        place[3][2] = 0.0f;
        place[3][3] = 1.0f;
        int left = 0;
        int right = 0;
        int top = 0;
        int bottom = 0;
        for (int i = 0; i < 4; i++) {
            sceVu0FVECTOR point;
            sceVu0ApplyMatrix(point, mtx, place[i]);
            g_EspCornerQ[i] = 1.0f / point[3];
            sceVu0ScaleVector(point, point, g_EspCornerQ[i]);
            sceVu0FTOI4Vector(pCorner[i], point);
            if (m_DepthOffset != 0.0f) {
                pCorner[i][2] += (int)offset;
            }
            if (pCorner[i][2] < 0) {
                return -1;
            }
            int x = pCorner[i][0];
            int y = pCorner[i][1];
            if (x < 0xA0 || x > 0xFF60) {
                return -1;
            }
            if (y < 0xA0 || y > 0xFF60) {
                return -1;
            }
            left += x < (0x800 - DISPLAY_W / 2) << 4;
            right += x > (0x800 - DISPLAY_W / 2 + DISPLAY_W) << 4;
            top += y < DISPLAY_TOP << 4;
            bottom += y > (DISPLAY_TOP + DISPLAY_H) << 4;
        }
        if (left == 4 || right == 4 || top == 4 || bottom == 4) {
            return -1;
        }
    }
    return z;
}
