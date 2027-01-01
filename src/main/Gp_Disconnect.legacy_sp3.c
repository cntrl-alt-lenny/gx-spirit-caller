/* Ends the connection to the presence server, unless there is none or it is idle. */
#include "game/buddy_profiles.h"
#include "game/buddy_service.h"

void Gp_Disconnect(GpConnection **obj) {
    GpConnection *inner;

    if (obj == 0) {
        return;
    }

    inner = *obj;
    if (inner == 0) {
        return;
    }

    if (inner->isIdle != 0) {
        return;
    }

    Gpi_Disconnect(obj, 1);
    Gpi_ResetConnection(obj);
}
