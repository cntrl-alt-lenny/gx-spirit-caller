#include "../game/story_events.h"
#include "../game/story_tables.h"

unsigned int Duel_GetBaseResultAmount(int i) {
    if (i == 0) {
        return 0;
    }
    /* The original indexes the second halfword by a doubled index. */
    return ((const unsigned short *)gPlayerLevelTable)[(i - 1) * 2 + 1];
}
