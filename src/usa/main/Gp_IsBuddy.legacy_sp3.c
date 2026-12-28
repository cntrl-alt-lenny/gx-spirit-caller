#include "../game/buddy_service.h"

int Gp_IsBuddy(GpConnection **connection, int profileId) {
    GpConnection *c;
    GpProfile *profile;

    if (connection == 0) {
        goto ret0_early;
    }
    c = *connection;
    if (c != 0) {
        goto main_path;
    }
ret0_early:
    return 0;
main_path:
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
