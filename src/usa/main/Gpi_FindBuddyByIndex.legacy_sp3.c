#include "../game/buddy_service.h"

/* Returns null if no buddy has the index. */
GpProfile *Gpi_FindBuddyByIndex(GpConnection **connection, int index) {
    GpBuddySearch search;

    search.index = index;
    search.found = 0;
    Gpi_VisitProfiles(connection, Gpi_MatchBuddyIndex, &search);
    return search.found;
}
