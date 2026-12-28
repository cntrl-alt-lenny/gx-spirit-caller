/* Sets parameter 25 (one byte) of the tracks in trackMask of a sound player. */
extern void SNDi_SetTrackParam(int playerNumber, int trackMask, int param, int value, int flag);

void Snd_WriteTrackParam25(int playerNumber, int trackMask, int value) {
    SNDi_SetTrackParam(playerNumber, trackMask, 25, value, 1);
}
