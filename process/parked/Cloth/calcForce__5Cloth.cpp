/* 93.33%, 330 of 329 instructions. Only the second pair of loops is left: the game takes 1 (of `m_IsFix != 1`), 0.0f and 1.0f (both of normalize()) out of
 * the loop over x (0.0f in $f21, 1.0f in $f20), ours keeps them inside. The compiler moves a constant with life 1 only when the loop has at most 64
 * instructions (loop with a call, 3 less with each one moved; measured); ours has 75 (`tools/loops.py`), and the game's text cannot have fewer than about 60.
 * With the three as variables in front of the loop everything else in it is right (96.66%), registers too: so it is only the moving.
 * Excluded: another form of normalize() (hitBall and hitCapsule match and need the present one), references and pointers to the point in all places,
 * `continue`, getPoint() written out each time, a pointer of the whole function in these loops, plain variables in place of Gravity() and AirDrag().
 * Right already: `p` declared at the top and used in the last loops (it gives the copy to $s1).
 * Next idea: something that gives each of the three constants a second use in the loop or a longer life, and that is gone at the end. */
void Cloth::calcForce() {
    CLOTH_POINT *p;
    for (int y = 0; y <= m_DivY; y++) {
        for (int x = 0; x <= m_DivX; x++) {
            getPoint(x, y).m_Force.set(0.0f, 0.0f, 0.0f);
        }
    }
    for (int y = 0; y <= m_DivY; y++) {
        for (int x = 0; x <= m_DivX; x++) {
            CLOTH_POINT &p = getPoint(x, y);
            if (p.m_IsFix != 1) {
                p.m_Force.y += Gravity() * p.m_Mass;
                cVec dir = getPoint(x, y).m_Speed.normalize();
                CLOTH_POINT &q = getPoint(x, y);
                cVec drag = dir * q.m_Speed.magnitudeSq() * AirDrag();
                q.m_Force -= drag;
            }
        }
    }
    CLOTH_SPRING *spring = m_pSpring;
    for (int i = 0; i < m_SpringNum; i++, spring++) {
        cVec diff = spring->m_pPoint[0]->m_Pos - spring->m_pPoint[1]->m_Pos;
        cVec speed = spring->m_pPoint[0]->m_Speed - spring->m_pPoint[1]->m_Speed;
        f32 length = diff.magnitude();
        cVec force = diff / length * -((length - spring->m_Length) * spring->m_Power + speed.dot(diff) / length * spring->m_Damping);
        cVec back(-force.x, -force.y, -force.z);
        if (!spring->m_pPoint[0]->m_IsFix) {
            spring->m_pPoint[0]->m_Force += force;
        }
        if (!spring->m_pPoint[1]->m_IsFix) {
            spring->m_pPoint[1]->m_Force += back;
        }
    }
    for (int y = 0; y <= m_DivY; y++) {
        for (int x = 0; x <= m_DivX; x++) {
            p = &getPoint(x, y);
            if (p->m_IsFix != 1) {
                if (p->m_Force.magnitudeSq() > ForceMax() * ForceMax()) {
                    p->m_Force *= ForceMax() / sqrtf(p->m_Force.magnitudeSq());
                }
            }
        }
    }
}
