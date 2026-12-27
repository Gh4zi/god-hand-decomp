/* main:0x2bdbd0, 83%. The game reads the bit m_IsOn as one byte (lbu; xori 1; andi 1; bnez), here it is lw; andi; xori.
   systemInit sets the same bit with lw; ori; sw and matches with u32 m_IsOn : 1.
   Excluded: m_IsOn, m_IsOn == 1, an early return, isOff() of type bool, a bool local, m_IsOn ^ 1 in a bool (91%: only lw for lbu is left).
   Next: another type of the member (a union of a word and bits, bool as a bit field) that still gives lw; ori; sw in systemInit. */
#include "cPadVib.h"

void cPadVib::moveCk() {
    if (!isOff()) {
        move();
    }
}
