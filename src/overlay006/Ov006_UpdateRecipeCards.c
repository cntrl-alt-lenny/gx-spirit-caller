#include "game/ov006_core.h"

extern const char gOv006_PathRecipeCard[];      /* a picture; %d is the card */

enum { DECK_COLUMNS = 10 };                     /* at least */

/* The cards of the recipe at the cursor, small, on the upper screen: the deck in four rows, then
 * the side deck and the fusion deck. A copy that the player does not have looks different. load
 * says whether the recipe is new; every caller gives 1. */
int Ov006_UpdateRecipeCards(RecipePage *page, int load) {
    CardStore *store = &gOv006_CardStore;
    int counts[3];
    int group;
    int index;
    int card;
    int copy;
    int i;
    void *object;
    int flags;
    int columns;
    int column;
    int deckCount;
    int x;
    int y;
    int order;
    int lastCard;
    int owned;
    char *path;
    int longRow;
    int sideCount;
    int fusionCount;
    int hasRecipe = 0;

    if (load) {
        RecipeKind kind;
        int row;
        int first;
        int j;

        kind = GetRecipeKind(page);
        first = page->places[page->kind].first;
        row = page->places[page->kind].row;
        hasRecipe = Ov006_HasRecipe(store, kind, first + row, 0);
        for (j = 0; j < 3; j++) {
            counts[j] = 0;
        }
        copy = 0;
        owned = 0;
        lastCard = -1;
        if (hasRecipe) {
            Ov006_ShowRecipe(store, kind, first + row);
            counts[0] = Ov006_GetShownCount(store, LIST_DECK, 1);
            counts[1] = Ov006_GetShownCount(store, LIST_SIDE, 1);
            counts[2] = Ov006_GetShownCount(store, LIST_FUSION, 1);
            LoadQueue_Reset();
        }
    }
    ScriptObject_SetValue(Script_FindObject(page->cards, OBJECT_SPRITE, 0), VALUE_FLAGS, OBJECT_SHOWN);
    path = page->cardPaths[0];
    for (i = 0; i < RECIPE_CARDS; i++) {
        deckCount = counts[0];
        sideCount = counts[1];
        longRow = (deckCount + 3) / 4;
        fusionCount = counts[2];
        if (i < MAX_DECK) {
            group = 0;
            index = i;
        } else if (i < MAX_DECK + MAX_SIDE) {
            group = 1;
            index = i - MAX_DECK;
        } else {
            group = 2;
            index = i - (MAX_DECK + MAX_SIDE);
        }
        card = 0;
        if (load) {
            if (hasRecipe && index < counts[group]) {
                card = Ov006_GetShownCard(store, group + LIST_DECK, index, 1);
            } else {
                card = 0;
            }
            OS_SPrintf(path, gOv006_PathRecipeCard, card);
        }
        if (load) {
            if (card == lastCard) {
                copy++;
            } else {
                lastCard = card;
                copy = 0;
                owned = Card_GetOwnedCount(card);
            }
        }
        object = Script_FindObject(page->cards, OBJECT_SPRITE, i + 1);
        flags = 0xc1;
        if (load) {
            flags |= 0x200;
            if (copy >= owned) {
                flags |= OBJECT_OFF;
            }
        }
        if (card == 0) {
            flags = 0;
        }
        switch (group) {
        case 0:
            if (deckCount <= 4 * DECK_COLUMNS) {
                columns = DECK_COLUMNS;
            } else {
                columns = longRow;
            }
            column = index % columns;
            x = column * 180 / (columns - 1) + 38;
            y = index / columns * 28 + 19;
            order = columns - column;
            break;
        case 1:
            columns = sideCount;
            if (columns <= DECK_COLUMNS) {
                columns = DECK_COLUMNS;
            }
            x = index * 180 / (columns - 1) + 38;
            order = MAX_SIDE - index;
            y = 140;
            break;
        case 2:
            columns = fusionCount;
            if (columns <= DECK_COLUMNS) {
                columns = DECK_COLUMNS;
            }
            x = index * 180 / (columns - 1) + 38;
            order = MAX_FUSION - index;
            y = 175;
            break;
        }
        ScriptObject_SetValue(object, VALUE_PICTURE, i);
        ScriptObject_SetValue(object, VALUE_X, x);
        ScriptObject_SetValue(object, VALUE_Y, y);
        ScriptObject_SetValue(object, VALUE_PRIORITY, 0);
        ScriptObject_SetValue(object, VALUE_ORDER, order);
        ScriptObject_SetValue(object, VALUE_FLAGS, flags);
        path += sizeof(page->cardPaths[0]);
    }
    return 1;
}
