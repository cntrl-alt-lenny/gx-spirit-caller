extern void SNDi_SetTrackParam(int tracks, int b, int param, int value, int flag);

void SND_SetTrackVolume(int tracks, int b, int value) {
    SNDi_SetTrackParam(tracks, b, 10, value, 2);
}
