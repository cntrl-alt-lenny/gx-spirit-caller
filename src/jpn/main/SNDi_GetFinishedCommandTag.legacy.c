/* SNDi_GetFinishedCommandTag: StyleA 927e4-family -> helper(g, 4); return *(int)g. */
extern int DC_InvalidateRange(int p, int k);
extern char *data_021a81a0;
int SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange((int)data_021a81a0, 4);
    return *(int *)data_021a81a0;
}
