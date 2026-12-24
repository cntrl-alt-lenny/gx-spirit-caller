/* SND_SetPlayerTempoRatio: thunk — `SNDi_SetPlayerParam(a, 0x1a, b, 2)`. */

extern void SNDi_SetPlayerParam(int a, int b, int c, int d);
void SND_SetPlayerTempoRatio(int a, int b) {
    SNDi_SetPlayerParam(a, 0x1a, b, 2);
}
