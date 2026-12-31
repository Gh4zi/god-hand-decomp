/* 98.59%, 498 instructions for 498. Needs `static` for the four arrays below.
   Open: 1. in front of the second loop `mov.s $f21,$f20` (1.0f, taken out of the loop) stands two instructions too early: ours is taken out by the first run of loop.c, in front of the address of g_EspCornerQ;
   the game has it behind that address. 2. the second loop: `x < (0x800 - DISPLAY_W / 2) << 4`: with the plain text 0x800 is loaded too early and all registers of the block change (96.6%);
   `-(DISPLAY_W / 2) + 0x800` puts them right but gives `negu; addiu` for `li; subu`. All orders of the four tests and all limits as locals are excluded for the second loop.
   Solved: m_Flag is loaded again for FLAG_BIT_200 when the two pivots are turned in an inline function (its end ends the block of cse); 1.0f and 0.0f leave the second loop when they are values with a life of
   more than one instruction: an argument of an inline function, or a local. The same inline function may help esp18::Trans, esp08, esp01, draw. */
static sceVu0FVECTOR s_Center;
static sceVu0FVECTOR s_Origin;
static sceVu0FVECTOR s_Place[4];
static sceVu0IVECTOR s_Corner[4]; /* the place of each corner on the screen */

inline f32 divide(f32 a, f32 b) { return a / b; }

inline void flipPivot(int flag, f32 &x, f32 &y) {
    if (flag & espBase::FLAG_FLIP_S) {
        x = 1.0f - x;
    }
    if (flag & espBase::FLAG_FLIP_T) {
        y = 1.0f - y;
    }
}

int espBase::calcCorner(sceVu0IVECTOR *pCorner)
{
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
    flipPivot(m_Flag, pivotX, pivotY);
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
            g_EspCornerQ[i] = divide(1.0f, point[3]);
            sceVu0ScaleVector(point, point, g_EspCornerQ[i]);
            sceVu0FTOI4Vector(pCorner[i], point);
            f32 zero = 0.0f;
            if (m_DepthOffset != zero) {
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
            left += x < (-(DISPLAY_W / 2) + 0x800) << 4;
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
