/* never compiled. Needs a declaration of the function 0x1c2318 in cOmItem.h (it sets m_Rno2 = 2 and field_0x630 = 0) and a name for the table 0x3bf878 (6 members of cEm00, by m_Rno1);
   the same form fits 0x24c0f0 (table 0x3bf738). */
extern void (cEm00::*DieTbl[])(); /* by m_Rno1 */

void cEm00::func_0025E600() {
    dropBomb(0, 0);
    dropBomb(1, 0);
    dropWeapon();
    if (field_0x70c) {
        field_0x70c->func_001C2318();
        field_0x70c = 0;
    }
    if (field_0x730) {
        field_0x730->setDrop();
        field_0x730 = 0;
    }
    breakBalls();
    if (field_0x738) {
        field_0x738->setVanish();
        field_0x738 = 0;
    }
    if (field_0x6f0) {
        field_0x6f0->setActA0();
    }
    if (field_0x708) {
        field_0x708->setActB0();
    }
    if (m_Flag2 & FLAG2_CLOTH_WIND) {
        KillEffect(this, 1, eEspEraseMode_2);
        m_Flag2 &= ~FLAG2_CLOTH_WIND;
    }
    m_IsAttackHit = 0;
    if (m_Rno1 >= 5) {
        m_Rno1 = 0;
    }
    (this->*DieTbl[m_Rno1])();
}
