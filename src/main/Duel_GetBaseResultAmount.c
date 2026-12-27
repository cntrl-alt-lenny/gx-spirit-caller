extern unsigned short data_020b4bd4[];

unsigned int Duel_GetBaseResultAmount(int i) {
    if (i == 0) {
        return 0;
    }
    return data_020b4bd4[(i - 1) * 2 + 1];
}
