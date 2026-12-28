/* Sound_SetTrackParam26: thunk — `Sound_SetTrackParams26And25` with r2 = ~0. */

extern int Sound_SetTrackParams26And25(int id, int param26, int param25);

int Sound_SetTrackParam26(int a, int b) {
    return Sound_SetTrackParams26And25(a, b, (int)~0);
}
