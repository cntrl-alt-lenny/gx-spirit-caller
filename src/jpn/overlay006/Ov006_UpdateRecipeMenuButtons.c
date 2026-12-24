#include "../game/ov006_tables.h"

int Ov006_UpdateRecipeMenuButtons(RecipePage *page) {
    void *object;
    int i;
    int picture;
    MenuButton *button = gOv006_RecipeMenuButtons;

    for (i = 0; i < DECK_MENU_BUTTONS; button++, i++) {
        object = Script_FindObject(page->menu, OBJECT_SPRITE, i);
        if (i >= DECK_MENU_SAVE && i <= DECK_MENU_NAME_DECK) {
            if (button->column == page->column && button->row == page->row && page->ready != 0) {
                picture = button->chosenPicture;
            } else {
                picture = button->picture;
            }
        } else {
            if (i == page->button) {
                picture = button->pressedPicture;
            } else {
                picture = button->picture;
            }
        }
        ScriptObject_SetValue(object, VALUE_PICTURE, i);
        ScriptObject_SetValue(object, VALUE_X, button->x);
        ScriptObject_SetValue(object, VALUE_Y, button->y);
        ScriptObject_SetValue(object, VALUE_PRIORITY, button->priority);
        ScriptObject_SetValue(object, VALUE_ORDER, button->order);
        ScriptObject_SetValue(object, VALUE_SET, button->set);
        ScriptObject_SetValue(object, VALUE_SPRITE, picture);
        ScriptObject_SetValue(object, VALUE_PALETTE, gOv006_RecipeMenuPalettes[i]);
        ScriptObject_SetValue(object, VALUE_FLAGS, 0x1c1);
    }
    return 1;
}
