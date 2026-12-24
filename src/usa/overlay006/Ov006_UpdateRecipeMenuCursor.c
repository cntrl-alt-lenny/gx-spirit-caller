#include "../game/ov006_core.h"

int Ov006_UpdateRecipeMenuCursor(RecipePage *page) {
    int row = page->row;
    int column = page->column;
    Dialog *dialog = &gOv006_Dialog;
    MenuButton *button = &gOv006_RecipeMenuButtons[row * DECK_MENU_COLUMNS + 1 + column];
    void *object = Script_FindObject(page->menu, OBJECT_SPRITE, DECK_MENU_BUTTONS);
    int flags;

    if (page->ready != 0) {
        flags = 0xc9;
        if (!IsDialogOpen(dialog)) {
            flags |= 0x20;
        }
    } else {
        flags = 0;
    }
    ScriptObject_SetValue(object, VALUE_X, button->x + 20);
    ScriptObject_SetValue(object, VALUE_Y, button->y + 20);
    ScriptObject_SetValue(object, VALUE_PRIORITY, button->priority);
    ScriptObject_SetValue(object, VALUE_ORDER, button->order);
    ScriptObject_SetValue(object, VALUE_FLAGS, flags);
    return 1;
}
