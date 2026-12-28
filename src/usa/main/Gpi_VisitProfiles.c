#include "../game/buddy_service.h"

/* Calls `visit` for every profile until it returns 0; returns 1 if none did. */
int Gpi_VisitProfiles(GpConnection **connection, GpProfileVisitor visit, void *arg) {
    GpConnection *c = *connection;
    GpProfileVisit call;

    call.visit = visit;
    call.arg = arg;
    call.connection = connection;
    return GsHash_FindByCallback(c->profileList.table, Gpi_CallProfileCallback, &call) == 0;
}
