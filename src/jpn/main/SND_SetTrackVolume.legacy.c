extern void SNDi_SetTrackParam(int playerNumber, int trackMask, int param, int value, int flag);

void SND_SetTrackVolume(int playerNumber, int trackMask, int value) {
    SNDi_SetTrackParam(playerNumber, trackMask, 10, value, 2);
}
