extern void SNDi_SetPlayerParam(int player, int b, int value, int d);

void SND_SetPlayerChannelPriority(int a, int b) {
    SNDi_SetPlayerParam(a, 4, b, 1);
}
