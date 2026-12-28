extern int DC_InvalidateRange(int p, int k);
extern char *gSndSharedWork;

int SND_GetChannelStatus(void) {
    DC_InvalidateRange((int)(gSndSharedWork + 8), 2);
    return *(unsigned short *)(gSndSharedWork + 8);
}
