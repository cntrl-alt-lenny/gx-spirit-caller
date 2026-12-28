#include "../game/buddy_service.h"

void Gpi_RemoveProfileById(GpConnection **connection, int profileId) {
    GpConnection *c = *connection;
    GpProfile *profile;

    if (Gpi_FindProfile(connection, profileId, &profile) == 0) {
        return;
    }
    GsHash_DeleteItem(c->profileList.table, profile);
}
