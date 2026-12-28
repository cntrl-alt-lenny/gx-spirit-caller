typedef struct {
    char _0[0xd0b];
    unsigned char lo : 4;
    unsigned char retries : 4;
    char _d0c[0x5];
    signed char slot;
    unsigned char count;
    char _d13[0x3];
    unsigned short mask;
} game_0203e400_t;
typedef struct {
    char _0[0xd0b];
    unsigned char lo : 4;
    unsigned char retries : 4;
    char _d0c[0x5];
    unsigned char slot;
    char _d12[0x3];
    unsigned char fd15;
} game_0203e870_t;
extern int DwcAp_BuildScanList(int a0);
extern int DwcAp_PrepareScanListOrRetry(game_0203e400_t *g);
extern int DwcAp_StartSearchRound(game_0203e870_t *g);
extern void DwcAp_StartSearchForState(int mode);
int DwcAp_AdvanceSearch(game_0203e400_t *g, int state) {
    switch (state) {
    case 3:
        if (g->count != 0 || g->mask != 0) {
            if (DwcAp_BuildScanList(1) != 0) {
                state = 4;
            } else {
                state = DwcAp_PrepareScanListOrRetry(g);
            }
        } else {
            if (g->retries >= 1) {
                state = 6;
            } else {
                state = DwcAp_StartSearchRound((game_0203e870_t *)g);
            }
        }
        break;
    case 4:
        state = DwcAp_PrepareScanListOrRetry(g);
        break;
    case 5:
        if (g->retries >= 1) {
            state = 6;
        } else {
            state = DwcAp_StartSearchRound((game_0203e870_t *)g);
        }
        break;
    }
    DwcAp_StartSearchForState(state);
    return state;
}
