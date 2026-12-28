#include "../game/story_tables.h"

extern const char *Deck_GetFile(int index);

const char *Recipe_GetDeckFile(int recipe) {
    return Deck_GetFile(gRecipeDeckNumbers[recipe]);
}
