extern int DC_InvalidateRange(int p, int k);
extern char *gSndSharedWork;

int SND_GetPlayerStatus(void) {
    DC_InvalidateRange((int)(gSndSharedWork + 4), 4);
    return *(int *)(gSndSharedWork + 4);
}
