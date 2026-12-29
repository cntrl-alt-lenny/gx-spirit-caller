#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"
#include "../game/wireless_scan.h"
#include <nitro/wcm.h>

typedef struct {
    unsigned char f0;
    unsigned char kind;
    unsigned char _2[0x2];
} player_0203e2f0_t;

typedef struct {
    char              _0[0x444];
    player_0203e2f0_t players[0xb];
    char              _470[0x89c];
    unsigned char     mode : 4;
    unsigned char     _4 : 2;
    unsigned char     link : 2;
    unsigned char     _d0d;
    unsigned char     state;
    char              _d0f[0x4];
    unsigned char     self;
} game_0203e2f0_t;

int DwcAp_StepRadioCleanup(void) {
    game_0203e2f0_t *g = DwcAp_GetWorkBlock(0x10);
    unsigned int r = 9;

    switch (WCM_GetPhase()) {
    case 3:
        r = g->state;
        if (g->link == 1) {
            g->players[g->self].f0 = 0;
            r = 7;
        } else if (r >= 3 && r <= 5) {
            DwcAp_StartSearchForState(r);
        }
        break;
    case 6:
        WCM_EndSearchAsync();
        break;
    case 9:
        WCM_DisconnectAsync();
        break;
    case 12:
        WCM_TerminateAsync();
        DwcAp_RecordError(4);
        r = 0x11;
        break;
    case 11:
        DwcAp_RecordError(0);
        r = 0x11;
        break;
    }
    return r;
}
