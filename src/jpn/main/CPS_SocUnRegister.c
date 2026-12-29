#include "../game/cps.h"

void CPS_SocUnRegister(void) {
    gOsThreadInfo.current->socket = 0;
}
