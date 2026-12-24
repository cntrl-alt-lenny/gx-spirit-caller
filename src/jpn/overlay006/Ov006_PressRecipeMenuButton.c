#include "../game/ov006_core.h"

/* Does what the button at the cursor stands for. Returns 1 when the menu ends with that. */
int Ov006_PressRecipeMenuButton(RecipePage *page) {
    int button = DECK_MENU_BUTTON(page->column, page->row);

    switch (button) {
    case DECK_MENU_SAVE:
        page->purpose = RECIPES_TO_SAVE;
        goto openList;                  /* one end for all four in the original */
    case DECK_MENU_READ:
        page->purpose = RECIPES_TO_READ;
        goto openList;
    case DECK_MENU_RENAME:
        page->purpose = RECIPES_TO_RENAME;
        goto openList;
    case DECK_MENU_DELETE:
        page->purpose = RECIPES_TO_DELETE;
    openList:
        PLAY_SOUND(SOUND_DECIDE);
        page->toList = 1;
        return 1;
    case DECK_MENU_EMPTY:
        PLAY_SOUND(SOUND_DECIDE2);
        page->request.kind = RECIPE_REQUEST_DIALOG;
        page->request.a = DIALOG_EMPTY_DECK;
        page->request.b = 0;
        break;
    case DECK_MENU_RESET:
        PLAY_SOUND(SOUND_DECIDE2);
        page->request.kind = RECIPE_REQUEST_DIALOG;
        page->request.a = DIALOG_RESET_DECK;
        page->request.b = 0;
        break;
    case DECK_MENU_NAME_DECK:
        PLAY_SOUND(SOUND_DECIDE);
        page->toList = 0;
        page->result = RECIPE_RESULT_NAME_DECK;
        return 1;
    case DECK_MENU_BACK:
    default:
        break;
    }
    return 0;
}
