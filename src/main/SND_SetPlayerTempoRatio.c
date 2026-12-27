extern void SNDi_SetPlayerParam(int player, int b, int value, int d);

void SND_SetPlayerTempoRatio(int a, int b) {
    SNDi_SetPlayerParam(a, 0x1a, b, 2);
}
