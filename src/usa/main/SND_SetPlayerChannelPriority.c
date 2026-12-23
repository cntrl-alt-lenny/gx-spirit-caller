/* SND_SetPlayerChannelPriority: thunk — `SNDi_SetPlayerParam(a, 4, b, 1)`. */

extern int SNDi_SetPlayerParam(int a, int b, int c, int d);
int SND_SetPlayerChannelPriority(int a, int b) {
    return SNDi_SetPlayerParam(a, 4, b, 1);
}
