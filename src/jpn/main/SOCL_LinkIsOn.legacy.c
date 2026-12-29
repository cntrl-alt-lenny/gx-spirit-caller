#include "../game/socket_service.h"

extern unsigned char *WCM_GetApMacAddress(void);

int SOCL_LinkIsOn(void) {
    return WCM_GetApMacAddress() != 0;
}
