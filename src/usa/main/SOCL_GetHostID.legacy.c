#include "../game/sockets.h"
#include "../game/system_start.h"
#include "../game/thread_ops.h"
#include "../game/cps_addresses.h"
#include "../game/socket_config.h"

unsigned int SOCL_GetHostID(void) {
    int address = gOwnIpAddress;

    if (address == 0) {
        if ((gSOCLi_DhcpState & 3) == 1 && OS_GetProcMode() != 0x12) {
            OS_Sleep(10);
        }
    } else if (gSoclSavedIpAddress == 0) {
        gSoclSavedIpAddress = address;
    }
    return gOwnIpAddress;
}
