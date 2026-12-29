#include "../game/dwc_account.h"

extern char gDwcAccBase32Digits[];

void DWCi_Acc_U64ToString32(unsigned long long v, int bits, char *out) {
    int n = (bits + 4) / 5;
    int i;
    char *tbl = gDwcAccBase32Digits;

    for (i = 0; i < n; i++) {
        *(out + n - 1 - i) = tbl[v & 0x1f];
        v >>= 5;
    }
    out[n] = 0;
}
