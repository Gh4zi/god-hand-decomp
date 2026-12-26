/* the compiler makes xor, sltiu; the game has bne and two returns; excluded: if, else, switch, test of this */
int ESP_CONTROL::isValid() {
    switch (m_Magic) {
    case 0xCDCDCDCD:
        return 1;
    }
    return 0;
}
