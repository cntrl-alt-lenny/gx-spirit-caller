#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"

typedef struct {
    char           _0[0xd16];
    unsigned short mask;
} game_0203eb14_t;

void DwcAp_MarkChannel(unsigned int n) {
    game_0203eb14_t *g = DwcAp_GetWorkBlock(0x10);

    if (n > 0xd) {
        n = 0xd;
    }
    g->mask |= 1 << (n - 1);
}
