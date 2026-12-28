#include "../game/buddy_service.h"

/* Hands one profile of the table to the visitor of Gpi_VisitProfiles. */
int Gpi_CallProfileCallback(void *profile, void *visit) {
    GpProfileVisit *call = visit;

    return call->visit(call->connection, profile, call->arg);
}
