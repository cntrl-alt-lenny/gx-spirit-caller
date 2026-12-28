#include "../game/buddy_service.h"

/* Returns 1 if the profile is stored here. `out` may be null; it gets null for a missing one. */
int Gpi_FindProfile(GpConnection **connection, int profileId, GpProfile **out) {
    GpConnection *c = *connection;
    GpProfile key;
    GpProfile *found;

    key.profileId = profileId;
    found = GsHash_FindItem(c->profileList.table, &key);
    if (out != 0) {
        *out = found;
    }
    return found != 0;
}
