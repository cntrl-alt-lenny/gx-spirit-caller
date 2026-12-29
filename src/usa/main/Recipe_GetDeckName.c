#include "../game/deck.h"
#include "../game/story_tables.h"

char *Recipe_GetDeckName(int recipe) {
    return Deck_GetName(gRecipeDeckNumbers[recipe]);
}
