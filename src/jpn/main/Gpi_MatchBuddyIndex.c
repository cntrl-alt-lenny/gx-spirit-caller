#include "../game/buddy_service.h"

/* A GpProfileVisitor; `arg` is a GpBuddySearch. Returns 0, which ends the visit, for the buddy that
 * is looked for. */
int Gpi_MatchBuddyIndex(GpConnection **connection, GpProfile *profile, void *arg) {
    GpBuddySearch *search = arg;
    GpBuddy *buddy = profile->buddy;

    if (buddy && search->index == buddy->index) {
        search->found = profile;
        return 0;
    }
    return 1;
}
