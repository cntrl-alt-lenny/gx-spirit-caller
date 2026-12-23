/* SNDi_GetFinishedCommandTag: StyleA 928cc-family -> helper(g, 4); return *(int)g. */
extern int DC_InvalidateRange(int p, int k);
extern char *data_021a8280;
int SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange((int)data_021a8280, 4);
    return *(int *)data_021a8280;
}
