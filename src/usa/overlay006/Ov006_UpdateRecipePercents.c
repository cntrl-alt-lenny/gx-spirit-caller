#include "../game/ov006_core.h"

#define FIRST_PERCENT_SPRITE 9
enum { PICTURE_DIGITS = 8, PICTURE_PERCENT = 18 };

/* How many percent of the cards of each recipe the player has: three digits and the sign. */
int Ov006_UpdateRecipePercents(RecipePage *page) {
    ListPlace *place = &page->places[page->kind];
    RecipeKind kind;
    int row;
    int hasRecipe;
    int offset;
    int y;
    void *object;
    int flags;
    int i;
    int key;
    int picture;
    int x;
    int percent;
    int extraX;
    int hundreds;
    int tens;
    int ones;

    kind = GetRecipeKind(page);
    for (row = 0, offset = 0, y = 27; row < RECIPE_ROWS;
        row++, offset += 4, y += RECIPE_ROW_HEIGHT) {
        int first = place->first;

        hasRecipe = Ov006_HasRecipe(&gOv006_CardStore, kind, first + row, 0);
        if (hasRecipe == 0) {
            percent = 0;
        } else {
            percent = Ov006_GetRecipePercent(&gOv006_CardStore, kind, first + row);
        }
        i = 0;
        x = 180;
        hundreds = (percent % 1000) / 100;
        tens = (percent % 100) / 10;
        ones = percent % 10;
        for (; i < 4; x += 6, i++) {
            key = i + offset;
            object = Script_FindObject(page->list, OBJECT_SPRITE, key + FIRST_PERCENT_SPRITE);
            if (hasRecipe != 0) {
                flags = 0x1c1;
                switch (i) {
                case 0:
                    picture = hundreds + PICTURE_DIGITS;
                    if (percent < 100) {
                        flags = 0;
                    }
                    break;
                case 1:
                    picture = tens + PICTURE_DIGITS;
                    if (percent < 10) {
                        flags = 0;
                    }
                    break;
                case 2:
                    picture = ones + PICTURE_DIGITS;
                    break;
                default:
                    picture = PICTURE_PERCENT;
                    break;
                }
            } else {
                flags = 0;
                picture = flags;
            }
            if (i == 3) {
                extraX = 2;
            } else {
                extraX = 0;
            }
            ScriptObject_SetValue(object, VALUE_PICTURE, key + FIRST_PERCENT_SPRITE);
            ScriptObject_SetValue(object, VALUE_X, x + extraX);
            ScriptObject_SetValue(object, VALUE_Y, y);
            ScriptObject_SetValue(object, VALUE_PRIORITY, 3);
            ScriptObject_SetValue(object, VALUE_ORDER, 0);
            ScriptObject_SetValue(object, VALUE_SET, 0);
            ScriptObject_SetValue(object, VALUE_SPRITE, picture);
            ScriptObject_SetValue(object, VALUE_FLAGS, flags);
        }
    }
    return 1;
}
