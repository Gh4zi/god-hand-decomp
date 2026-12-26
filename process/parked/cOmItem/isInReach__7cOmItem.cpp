/* 88% in the form with isId() and `return ChkLine(..) ? 0 : 1;`. Open: how m_Id is compared with 0x3EC and 0x3ED one after the other (li; beq; li; bne),
   the branch bnez for the bit 0 of m_ItemFlag with `return 1`, and the result of ChkLine as 0 or 1 by a branch. */
int cOmItem::isInReach() {
    cVec pos = *getPos();
    cVec plPos = *Getplayer()->getPos();
    plPos.y += 0.5f;
    cVec diff;
    diff = pos - plPos;
    f32 range = 4.0f;
    if (bitTest(m_ItemFlag.m_Flag, ITEM_RANGE_LONG) == 1) {
        range = 16.0f;
    }
    if (getId() == 0x3EC || getId() == 0x3ED) {
        range = 1.0f;
    }
    if (diff.magnitudeSq() < range) {
        if ((m_ItemFlag.m_Flag & 1) == 0) {
            return 1;
        }
        int isHit = ChkLine(pos, plPos, 0, 0, 7, 0x204, 0, 0, 0, 0, 0, 0, true);
        if (isHit) {
            return 0;
        }
        return 1;
    }
    return 0;
}
