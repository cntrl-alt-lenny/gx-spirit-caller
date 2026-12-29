#include "../game/buddy_profiles.h"
#include "../game/buddy_service.h"

/* A GpProfileVisitor. Closes the gap a removed buddy leaves: `arg` is its index, and a buddy with a
 * higher one moves down by one. */
int Gpi_ShiftBuddyIndex(GpConnection **connection, GpProfile *profile, void *arg) {
    int removed = (int)arg;
    GpBuddy *buddy = profile->buddy;

    if (buddy != 0) {
        if (buddy->index > removed) {
            buddy->index--;
        }
    }
    return 1;
}
