#include "../game/story_tables.h"

extern char *Deck_GetName(int index);

char *Recipe_GetDeckName(int recipe) {
    return Deck_GetName(gRecipeDeckNumbers[recipe]);
}
