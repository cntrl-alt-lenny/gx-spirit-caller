/* Sets parameter 26 (one byte) of the tracks in trackMask of a sound player. */
extern void SNDi_SetTrackParam(int playerNumber, int trackMask, int param, int value, int flag);

void Snd_WriteTrackParam26(int playerNumber, int trackMask, int value) {
    SNDi_SetTrackParam(playerNumber, trackMask, 26, value, 1);
}
