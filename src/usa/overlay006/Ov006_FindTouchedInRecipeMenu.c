#include "../game/ov006_tables.h"

/* Returns 0 for nothing. */
int Ov006_FindTouchedInRecipeMenu(RecipePage *page, int x, int y, Touched *touched) {
    int i;
    TouchArea *area;

    touched->kind = TOUCH_NONE;
    touched->a = 0;
    touched->b = 0;
    area = gOv006_RecipeMenuTouchAreas;
    for (i = 0; i < DECK_MENU_BUTTONS; i++, area++) {
        if (x >= area->area.left && y >= area->area.top && x <= area->area.right
            && y <= area->area.bottom) {
            touched->kind = TOUCH_BUTTON;
            touched->a = area->button;
            return 1;
        }
    }
    touched->kind = TOUCH_NONE;
    return 0;
}
