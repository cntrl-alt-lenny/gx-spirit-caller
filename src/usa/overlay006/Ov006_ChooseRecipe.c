#include "../game/ov006_core.h"

/* Does with the recipe at the cursor what the list is for. Returns 1 when the page ends with that;
 * most purposes ask first. */
int Ov006_ChooseRecipe(RecipePage *page) {
    CardStore *store = &gOv006_CardStore;
    int number;
    int isPossible;
    int ends;
    RecipeKind kind = GetRecipeKind(page);

    isPossible = 0;
    ends = 0;
    number = CHOSEN_RECIPE(page);
    switch (page->purpose) {
    case RECIPES_TO_SAVE:
    case RECIPES_RECEIVED:
        page->request.kind = RECIPE_REQUEST_DIALOG;
        if (page->kind == RECIPE_OWN) {
            if (Ov006_HasRecipe(store, RECIPE_OWN, number, 0)) {
                page->request.a = DIALOG_OVERWRITE_RECIPE;
            } else {
                page->request.a = DIALOG_SAVE_RECIPE;
            }
            isPossible = 1;
        } else {
            page->request.a = DIALOG_CANNOT_SAVE_RECIPE;
        }
        page->request.b = 0;
        break;
    case RECIPES_TO_READ:
        if (page->kind == RECIPE_OWN) {
            if (Ov006_HasRecipe(store, RECIPE_OWN, number, 0)) {
                page->request.kind = RECIPE_REQUEST_DIALOG;
                page->request.a = DIALOG_READ_RECIPE;
                page->request.b = 0;
                isPossible = 1;
            }
        } else {
            if (Ov006_HasRecipe(store, RECIPE_SAMPLE, number, 0)) {
                page->request.kind = RECIPE_REQUEST_DIALOG;
                page->request.a = DIALOG_READ_RECIPE;
                page->request.b = 0;
                isPossible = 1;
            }
        }
        break;
    case RECIPES_TO_RENAME:
        if (page->kind == RECIPE_OWN && Ov006_HasRecipe(store, RECIPE_OWN, number, 0)) {
            page->result = RECIPE_RESULT_NAME_RECIPE;
            page->chosen = number;
            page->leaves = 1;
            isPossible = 1;
            ends = 1;
        }
        break;
    case RECIPES_TO_DELETE:
        if (page->kind == RECIPE_OWN && Ov006_HasRecipe(store, RECIPE_OWN, number, 0)) {
            page->request.kind = RECIPE_REQUEST_DIALOG;
            page->request.a = DIALOG_DELETE_RECIPE;
            page->request.b = 0;
            isPossible = 1;
        }
        break;
    case RECIPES_TO_VIEW:
        if (Ov006_HasRecipe(store, kind, number, 0)) {
            page->result = RECIPE_RESULT_SHOW;
            page->chosen = RECIPE_CHOICE(kind, number);
            page->leaves = 1;
            isPossible = 1;
            ends = 1;
        }
        break;
    case RECIPES_TO_SEND:
        if (page->kind == RECIPE_OWN && Ov006_HasRecipe(store, RECIPE_OWN, number, 0)) {
            page->request.kind = RECIPE_REQUEST_DIALOG;
            page->request.a = DIALOG_SEND_RECIPE;
            page->request.b = (int)Ov006_GetRecipe(store, RECIPE_OWN, number);
            isPossible = 1;
        }
        break;
    }
    if (ends) {
        PLAY_SOUND(SOUND_DECIDE);
    } else if (isPossible) {
        PLAY_SOUND(SOUND_DECIDE2);
    } else {
        PLAY_SOUND(SOUND_UNABLE);
    }
    return ends;
}
