#include "game/ov006_core.h"

/* The picture of the list has the first or the second tab in front, or no tabs. */
int Ov006_UpdateRecipeBackground(RecipePage *page) {
    int picture;

    if (page->frame != 0) {
        ScriptObject_SetValue(Script_FindObject(page->frame, OBJECT_BACKGROUND, 0), VALUE_FLAGS, OBJECT_SHOWN);
        ScriptObject_SetValue(Script_FindObject(page->frame, OBJECT_BACKGROUND, 1), VALUE_FLAGS, OBJECT_SHOWN);
    }
    if (page->menu != 0) {
        ScriptObject_SetValue(Script_FindObject(page->menu, OBJECT_BACKGROUND, 0), VALUE_FLAGS, OBJECT_SHOWN);
    }
    if (page->list != 0) {
        void *object = Script_FindObject(page->list, OBJECT_BACKGROUND, 0);

        if (gOv006_RecipePageKinds[page->purpose].shows == SHOWS_BOTH) {
            if (page->kind == RECIPE_OWN) {
                picture = 0;
            } else {
                picture = 1;
            }
        } else {
            picture = 2;
        }
        ScriptObject_SetValue(object, VALUE_FLAGS, OBJECT_SHOWN | 0x800);
        Script_SetSharedValue(SHARED_PICTURE, picture);
    }
    return 1;
}
