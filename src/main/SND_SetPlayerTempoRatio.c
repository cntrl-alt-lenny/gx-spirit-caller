/* SND_SetPlayerTempoRatio: thunk — `SNDi_SetPlayerParam(a, 0x1a, b, 2)`. */

extern int SNDi_SetPlayerParam(int a, int b, int c, int d);
int SND_SetPlayerTempoRatio(int a, int b) {
    return SNDi_SetPlayerParam(a, 0x1a, b, 2);
}
