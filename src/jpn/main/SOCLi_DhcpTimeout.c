#include "../game/socket_service.h"
#include "../game/socket_config.h"

void SOCLi_DhcpTimeout(void) {
    gSOCLi_DhcpState |= 0x2;
}
