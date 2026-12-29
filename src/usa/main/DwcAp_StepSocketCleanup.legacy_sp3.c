#include "../game/dwc_ap.h"
#include "../game/gs_sockets.h"
#include "../game/socket_service.h"

int DwcAp_StepSocketCleanup(void) {
    int r;

    if (SOCL_CalmDown() != 0) {
        return 0xb;
    }
    r = SOC_CleanUpSockets();
    if (r == 0 || r == -39) {
        return 9;
    }
    return 0xb;
}
