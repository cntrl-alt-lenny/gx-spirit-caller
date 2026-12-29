/* SOC_CleanUpSockets: minimal pass-through thunk to SOCL_Cleanup; its callers use the result. */

#include "../game/gs_sockets.h"
#include "../game/socket_service.h"

int SOC_CleanUpSockets(void) {
    return SOCL_Cleanup();
}
