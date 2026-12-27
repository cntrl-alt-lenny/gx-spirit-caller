extern int DC_InvalidateRange(int p, int k);
extern char *data_021a8280;

int SND_GetPlayerStatus(void) {
    DC_InvalidateRange((int)(data_021a8280 + 4), 4);
    return *(int *)(data_021a8280 + 4);
}
