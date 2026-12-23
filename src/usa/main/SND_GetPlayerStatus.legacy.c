/* SND_GetPlayerStatus: StyleA 927e4-family -> helper(g+4, 4); return *(int)(g+4). */
extern int DC_InvalidateRange(int p, int k);
extern char *data_021a81a0;
int SND_GetPlayerStatus(void) {
    DC_InvalidateRange((int)(data_021a81a0 + 4), 4);
    return *(int *)(data_021a81a0 + 4);
}
