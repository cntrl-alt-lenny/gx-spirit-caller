/* SND_GetChannelStatus: StyleA 927e4-family -> helper(g+8, 2); return *(u16)(g+8). */
extern int DC_InvalidateRange(int p, int k);
extern char *data_021a81a0;
int SND_GetChannelStatus(void) {
    DC_InvalidateRange((int)(data_021a81a0 + 8), 2);
    return *(unsigned short *)(data_021a81a0 + 8);
}
