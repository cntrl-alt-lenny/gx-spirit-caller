typedef struct {
    char           _0[0xd0b];
    unsigned char  lo : 4;
    unsigned char  retries : 4;
    char           _d0c[0x5];
    signed char    slot;
    char           _d12[0x4];
    unsigned short mask;
} game_0203e400_t;

extern int DwcAp_BuildScanList(int a0);
extern signed char DwcAp_GetNthSeenChannelIndex(int k);
extern int DwcAp_StartSearchRound(game_0203e400_t *g);

int DwcAp_PrepareScanListOrRetry(game_0203e400_t *g) {
    if (g->mask != 0 && DwcAp_BuildScanList(2) != 0) {
        g->slot = DwcAp_GetNthSeenChannelIndex(0);
        return 5;
    }
    if (g->retries >= 1) {
        return 6;
    }
    return DwcAp_StartSearchRound(g);
}
