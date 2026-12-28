extern unsigned short gPlayerLevelTable[];

unsigned int Duel_GetBaseResultAmount(int i) {
    if (i == 0) {
        return 0;
    }
    return gPlayerLevelTable[(i - 1) * 2 + 1];
}
