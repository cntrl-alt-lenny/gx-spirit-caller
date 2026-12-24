#include "../game/ov006_tables.h"

/* What is at a point of the screen: a button, a tab or a row. Returns 0 for nothing. */
int Ov006_FindTouchedInRecipeList(RecipePage *page, int x, int y, Touched *touched) {
    ListPlace *place = &page->places[page->kind];
    int i;
    TouchArea *area;
    int top;
    int j;
    int bottom;

    touched->kind = TOUCH_NONE;
    touched->a = 0;
    touched->b = 0;
    area = gOv006_RecipeListTouchAreas;
    for (i = 0; i < 2; i++, area++) {
        if (x >= area->area.left && y >= area->area.top && x <= area->area.right
            && y <= area->area.bottom) {
            touched->kind = TOUCH_BUTTON;
            touched->a = area->button;
            return 1;
        }
    }
    if (gOv006_RecipePageKinds[page->purpose].shows == SHOWS_BOTH) {
        area = gOv006_RecipeTabTouchAreas;
        for (i = 0; i < RECIPE_KINDS; i++, area++) {
            if (x >= area->area.left && y >= area->area.top && x <= area->area.right
                && y <= area->area.bottom) {
                touched->kind = TOUCH_TAB;
                touched->a = i;
                return 1;
            }
        }
    }
    for (j = 0, top = 30, bottom = 46; j < RECIPE_ROWS;
        j++, top += RECIPE_ROW_HEIGHT, bottom += RECIPE_ROW_HEIGHT) {
        if (j < 1 || place->scrolls || j < place->count) {
            if (x >= 15 && y >= top && x < 212 && y < bottom) {
                touched->kind = TOUCH_ROW;
                touched->a = j;
                return 1;
            }
        }
    }
    touched->kind = TOUCH_NONE;
    return 0;
}
