/* Duel_SetUpPuzzle: multi-field constant initialization (11 stores). Fixed
 * padding: `_pad_ba0` is 0x10 bytes (not 0x11) so `f_ba0` lands at 0xba0.
 */

typedef struct {
    char         _pad_b84[0xb84];
    int          f_b84;
    int          f_b88;
    int          f_b8c;
    char         _pad_ba0[0x10];   /* 0xb90..0xba0 (was 0x11 — off-by-one) */
    int          f_ba0;
    int          f_ba4;
    char         _pad_bbc[0x14];
    int          f_bbc;
    int          f_bc0;
    char         _pad_c3c[0x78];
    int          f_c3c;
    int          f_c40;
    int          f_c44;
    int          f_c48;
} state_02012560_t;

extern state_02012560_t gSharedState;

void Duel_SetUpPuzzle(int a, int b) {
    gSharedState.f_ba0 = 0;
    gSharedState.f_bbc = 0;
    gSharedState.f_bc0 = 0x1b;
    gSharedState.f_c3c = 0;
    gSharedState.f_c48 = 0;
    gSharedState.f_c40 = 0;
    gSharedState.f_c44 = 1;
    gSharedState.f_b88 = 3;
    gSharedState.f_b8c = a;
    gSharedState.f_b84 = 0x30;
    gSharedState.f_ba4 = b;
}
