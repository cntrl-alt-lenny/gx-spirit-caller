extern int DC_InvalidateRange(int p, int k);
extern char *gSndSharedWork;

int SNDi_GetFinishedCommandTag(void) {
    DC_InvalidateRange((int)gSndSharedWork, 4);
    return *(int *)gSndSharedWork;
}
