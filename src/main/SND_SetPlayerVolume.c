/* SND_SetPlayerVolume: thunk — `SNDi_SetPlayerParam(a, 6, b, 2)`. */

extern void SNDi_SetPlayerParam(int a, int b, int c, int d);
void SND_SetPlayerVolume(int a, int b) {
    SNDi_SetPlayerParam(a, 6, b, 2);
}
