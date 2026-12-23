/* SND_SetPlayerVolume: thunk — `SNDi_SetPlayerParam(a, 6, b, 2)`. */

extern int SNDi_SetPlayerParam(int a, int b, int c, int d);
int SND_SetPlayerVolume(int a, int b) {
    return SNDi_SetPlayerParam(a, 6, b, 2);
}
