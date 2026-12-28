#include "../game/ov006_core.h"
#include "../game/script_lists.h"

extern const u32 gRecipeListScript[], gRecipeListCardsScript[];     /* the scripts */

int Ov006_OpenRecipeList(RecipePage *page) {
    int i;
    char *path;
    CardStore *store;

    page->ready = 0;
    page->leaves = 0;
    page->isClosing = 0;
    page->closingFrame = 0;
    if (page->startsOnList) {
        RECIPE_PAGE_MEMORY->page.purpose = RECIPE_PAGE_MEMORY->place.purpose;
        RECIPE_PAGE_MEMORY->page.kind = RECIPE_PAGE_MEMORY->place.kind;
        RECIPE_PAGE_MEMORY->page.column = RECIPE_PAGE_MEMORY->place.column;
        RECIPE_PAGE_MEMORY->page.row = RECIPE_PAGE_MEMORY->place.row;
        for (i = 0; i < RECIPE_KINDS; i++) {
            gOv006_RecipePage.places[i].row = gOv006_RecipePagePlace.places[i].row;
            gOv006_RecipePage.places[i].first = gOv006_RecipePagePlace.places[i].first;
            gOv006_RecipePage.places[i].count = gOv006_RecipePagePlace.places[i].count;
            gOv006_RecipePage.places[i].flags = gOv006_RecipePagePlace.places[i].flags;
        }
    } else {
        int tabs;
        long i;

        page->kind = RECIPE_OWN;
        tabs = (gOv006_RecipePageKinds[page->purpose].shows == SHOWS_BOTH) ? 2 : 1;
        for (i = 0; i < tabs; i++) {
            RecipeKind kind;
            ListPlace *place = &page->places[i];

            page->places[i].row = 0;
            page->places[i].first = 0;
            kind = i != 0 ? RECIPE_SAMPLE : RECIPE_OWN;
            if (kind == RECIPE_OWN) {
                page->places[i].count = OWN_RECIPES;
            } else {
                page->places[i].count = Ov006_GetRecipeCount(&gOv006_CardStore, RECIPE_SAMPLE);
            }
            place->scrolls = page->places[i].count > RECIPE_ROWS ? 1 : 0;
        }
    }
    if (page->frame == 0) {
        page->frame = Script_Open(gRecipeFrameScript.words);
        Script_Start(page->frame);
    }
    if (page->menu != 0) {
        Script_Close(page->menu);
        page->menu = 0;
    }
    if (page->list == 0) {
        page->list = Script_Open(gRecipeListScript);
        Script_Start(page->list);
    }
    if (page->cards == 0) {
        page->cards = Script_Open(gRecipeListCardsScript);
        Script_Start(page->cards);
    }
    path = page->cardPaths[0];
    for (i = 0; i < RECIPE_CARDS; i++) {
        path[0] = 0;
        Script_SetPath(i, path);
        path += sizeof(page->cardPaths[0]);
    }
    store = &gOv006_CardStore;
    Ov006_KeepDeck(store);
    Ov006_UpdateRecipeBackground(page);
    Ov006_UpdateRecipeButtons(page, 1, 1, 1);
    Ov006_UpdateRecipeCards(page, 1);
    Ov006_SetUpRecipeScrollBar(page);
    Ov006_InitRecipeListText(page);
    Ov006_DrawRecipeListTitle(page);
    Ov006_DrawRecipeNames(page);
    Ov006_DrawRecipeSource(page);
    Ov006_DrawRecipeTabNames(page);
    if (page->purpose == RECIPES_RECEIVED) {
        page->request.kind = RECIPE_REQUEST_DIALOG;
        page->request.a = DIALOG_CHOOSE_PLACE;
        page->request.b = (int)Ov006_GetRecipe(store, RECIPE_DUEL, 0);
    }
    return 1;
}
