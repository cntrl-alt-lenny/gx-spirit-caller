#include "../game/deck.h"

#include <runtime/string_compare.h>

/* A failed lookup also selects deck zero. */
int Deck_FindByName(const char *name) {
    u32 i;

    for (i = 0; i < DECK_COUNT; i++) {
        if (strcmp(name, Deck_GetName(i)) == 0) {
            return i;
        }
    }
    return 0;
}
