extern void SNDi_SetPlayerParam(int player, int b, int value, int d);

void SND_SetPlayerVolume(int player, int volume) {
    SNDi_SetPlayerParam(player, 6, volume, 2);
}
