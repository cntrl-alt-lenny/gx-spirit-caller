#include "../game/ov006_core.h"

/* Returns 1 when something has changed. */
int Ov006_RunRecipeRequest(RecipePage *page) {
    ListRequest copy;
    CardStore *store = &gOv006_CardStore;
    Dialog *dialog = &gOv006_Dialog;
    ListRequest *request = &copy;
    int number;
    int changed;
    RecipeKind kind;

    kind = GetRecipeKind(page);
    number = CHOSEN_RECIPE(page);
    changed = 0;
    Copy32(&page->request, request, sizeof(ListRequest));
    page->request.kind = RECIPE_REQUEST_NONE;
    page->request.a = 0;
    page->request.b = 0;
    switch (request->kind) {
    case RECIPE_REQUEST_SAVE:
        Ov006_RestoreDeck(store);
        Ov006_SaveRecipe(store, number);
        if (page->purpose == RECIPES_RECEIVED) {
            page->result = RECIPE_RESULT_CHOSEN;
            page->chosen = RECIPE_CHOICE(kind, number);
            page->leaves = 1;
        }
        changed = 1;
        page->isClosing = 1;
        break;
    case RECIPE_REQUEST_READ:
        Ov006_LoadRecipeIntoDeck(store, kind, number);
        changed = 1;
        page->leaves = 1;
        break;
    case RECIPE_REQUEST_DELETE:
        PLAY_SOUND(SOUND_RECIPE_DELETE);
        Ov006_RestoreDeck(store);
        Ov006_DeleteRecipe(store, number);
        changed = 1;
        page->isClosing = 1;
        break;
    case RECIPE_REQUEST_CHOOSE:
        page->result = RECIPE_RESULT_CHOSEN;
        page->chosen = RECIPE_CHOICE(kind, number);
        changed = 1;
        page->leaves = 1;
        break;
    case RECIPE_REQUEST_EMPTY_DECK:
        Ov006_EmptyDeck(store);
        changed = 1;
        break;
    case RECIPE_REQUEST_RESET_DECK:
        Ov006_RebuildLists(store);
        changed = 1;
        break;
    case RECIPE_REQUEST_DIALOG:
        Ov006_SetDialogWindowTiles(dialog, 802, 9);
        Ov006_SetDialogTextTiles(dialog, 2, 10);
        Ov006_OpenDialog(dialog, request->a, request->b);
        break;
    }
    return changed;
}
