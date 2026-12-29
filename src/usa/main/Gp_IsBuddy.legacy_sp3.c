#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

int Gp_IsBuddy(GpConnection **connection, int profileId) {
    GpConnection *c;
    GpProfile *profile;

    if (connection == 0 || (c = *connection) == 0) {
        return 0;
    }
    if (c->isIdle != 0) {
        return 0;
    }
    if (Gpi_FindProfile(connection, profileId, &profile)) {
        if (profile->buddy != 0) {
            return 1;
        }
    }
    return 0;
}
