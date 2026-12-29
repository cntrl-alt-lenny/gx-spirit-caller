#include "../game/deck.h"
#include "../game/story_tables.h"

const char *Recipe_GetDeckFile(int recipe) {
    return Deck_GetFile(gRecipeDeckNumbers[recipe]);
}
