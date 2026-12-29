#include "../game/save.h"

/* A flag of a pack of cards, 0 for the first pack. The result is its bit, not 1. */
int Save_TestPackFlag(unsigned int pack) {
    int flags = SAVE_SPLIT_INT(0xff0, collectedPacks);

    return (1 << pack) & flags;
}
