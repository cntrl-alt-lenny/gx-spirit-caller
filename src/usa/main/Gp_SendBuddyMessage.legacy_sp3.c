#include "../game/buddy_service.h"
extern char gGpiDisconnectedError[];
extern char gGpInvalidMessageError[];

int Gp_SendBuddyMessage(GpConnection **pp, int a1, char *a2) {
    GpConnection *c;

    if (pp == 0 || (c = *pp) == 0) {
        return 2;
    }
    if (c->isIdle != 0) {
        return 0;
    }
    if (c->connectState == 4) {
        Gpi_SetErrorString(pp, gGpiDisconnectedError);
        return 2;
    }
    if (a2 == 0) {
        Gpi_SetErrorString(pp, gGpInvalidMessageError);
        return 2;
    }
    return Gpi_RouteBuddyMessage(pp, a1, 1, a2);
}
