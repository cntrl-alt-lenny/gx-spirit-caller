/* SND_SetPlayerChannelPriority: thunk — `SNDi_SetPlayerParam(a, 4, b, 1)`. */

extern void SNDi_SetPlayerParam(int a, int b, int c, int d);
void SND_SetPlayerChannelPriority(int a, int b) {
    SNDi_SetPlayerParam(a, 4, b, 1);
}
