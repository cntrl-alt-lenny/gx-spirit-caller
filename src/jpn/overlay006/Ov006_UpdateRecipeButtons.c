#include "../game/ov006_tables.h"

#define THUMB_WAY 53                /* pixels */

/* Each argument says whether one group of buttons is updated. */
int Ov006_UpdateRecipeButtons(RecipePage *page, int buttons, int tabs, int scrollBar) {
    ListPlace *place = &page->places[page->kind];
    void *object;
    int flags;
    int i;
    int y;
    MenuButton *button = gOv006_RecipeListButtons;
    int picture;
    int x;

    for (i = 0; i < RECIPE_BUTTONS; button++, i++) {
        if (i >= RECIPE_BUTTON_BACK && i <= RECIPE_BUTTON_SHOW) {
            if (buttons) {
                /* goes on */
            } else {
                continue;
            }
        } else if (i >= RECIPE_BUTTON_OWN && i <= RECIPE_BUTTON_SAMPLE) {
            if (tabs) {
                /* the same */
            } else {
                continue;
            }
        } else if (i >= RECIPE_BUTTON_SCROLL_BAR && i <= RECIPE_BUTTON_SCROLL_THUMB) {
            if (!scrollBar) {
                continue;
            }
        }
        object = Script_FindObject(page->list, OBJECT_SPRITE, i);
        flags = 0;
        if (i != RECIPE_BUTTON_SCROLL_BAR && (place->scrolls || i < RECIPE_BUTTON_SCROLL_BAR
            || i > RECIPE_BUTTON_SCROLL_THUMB || i == RECIPE_BUTTON_SCROLL_BAR)) {
            flags = 0x1c1;
            if (i == RECIPE_BUTTON_OWN) {
                switch (gOv006_RecipePageKinds[page->purpose].shows) {
                case SHOWS_OWN:
                    flags |= 2;
                    break;
                case SHOWS_SAMPLES:
                    flags = 0;
                    break;
                case SHOWS_BOTH:
                    if (page->kind == RECIPE_OWN) {
                        flags |= 2;
                    }
                    break;
                }
            } else if (i == RECIPE_BUTTON_SAMPLE) {
                switch (gOv006_RecipePageKinds[page->purpose].shows) {
                case SHOWS_OWN:
                    flags = 0;
                    break;
                case SHOWS_SAMPLES:
                    flags |= 2;
                    break;
                case SHOWS_BOTH:
                    if (page->kind == RECIPE_SAMPLE) {
                        flags |= 2;
                    }
                    break;
                }
            }
        }
        if (i == page->button) {
            picture = button->pressedPicture;
        } else if (place->scrolls) {
            int action = gOv005_ScrollBar.action;

            if ((action == SCROLL_THUMB && i == RECIPE_BUTTON_SCROLL_THUMB)
                || (action == SCROLL_BACK_ONE && i == RECIPE_BUTTON_SCROLL_BACK)
                || (action == SCROLL_ON_ONE && i == RECIPE_BUTTON_SCROLL_ON)) {
                picture = button->pressedPicture;
            } else {
                picture = button->picture;
            }
        } else {
            picture = button->picture;
        }
        x = button->x;
        y = button->y;
        if (place->scrolls && i == RECIPE_BUTTON_SCROLL_THUMB) {
            y += place->first * THUMB_WAY / (place->count - RECIPE_ROWS);
        }
        if (flags & 2) {
            y--;
        }
        ScriptObject_SetValue(object, VALUE_PICTURE, i);
        ScriptObject_SetValue(object, VALUE_X, x);
        ScriptObject_SetValue(object, VALUE_Y, y);
        ScriptObject_SetValue(object, VALUE_PRIORITY, button->priority);
        ScriptObject_SetValue(object, VALUE_ORDER, button->order);
        ScriptObject_SetValue(object, VALUE_SET, button->set);
        ScriptObject_SetValue(object, VALUE_SPRITE, picture);
        ScriptObject_SetValue(object, VALUE_FLAGS, flags);
    }
    return 1;
}
