#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"

typedef struct {
    char           _0[0xd16];
    unsigned short mask;
} game_0203eaa8_t;

signed char DwcAp_GetNthSeenChannelIndex(int k) {
    game_0203eaa8_t *g = DwcAp_GetWorkBlock(0x10);
    unsigned char i;
    unsigned char n;
    unsigned int mask = g->mask;

    if (mask == 0) {
        return -1;
    }
    for (i = 0, n = 0; i < 0xd; i++) {
        if (mask & (1 << i)) {
            if (n == k) {
                return i;
            }
            n++;
        }
    }
    return -1;
}
