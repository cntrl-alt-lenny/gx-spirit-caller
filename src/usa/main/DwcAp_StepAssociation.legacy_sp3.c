#include "../game/dwc_ap.h"
#include "../game/dwc_ap_scan.h"

struct DwcApWork;

int DwcAp_StepAssociation(void) {
    int v = DwcAp_GetState();
    struct DwcApWork *game;

    game = DwcAp_GetWorkBlock(0x10);
    switch (v) {
        case 7:
            v = DwcAp_PrepareFoundNetwork(game);
            break;
        case 8:
            v = DwcAp_TryConnect(game);
            break;
    }
    return v;
}
