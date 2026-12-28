/* Gives the running thread its socket. */
#include "../game/cps.h"

void CPS_SocRegister(CpsSocket *socket) {
    gOsThreadInfo.current->socket = socket;
}
