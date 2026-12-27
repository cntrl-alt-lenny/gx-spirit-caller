#include "../game/ov006_core.h"

enum {
    STEP_START, STEP_MENU, STEP_TO_LIST, STEP_LIST, STEP_TO_MENU, STEP_CLOSE, STEP_DONE
};
/* Bits of shared value 0; the scripts of the page wait for them. */
enum { SIGNAL_CLOSE = 1, SIGNAL_TO_LIST = 0x10, SIGNAL_TO_MENU = 0x20 };

/* Returns 1 when the page is finished; its result is in RecipePage.result. */
int Ov006_UpdateRecipePage(RecipePage *page) {
    int signals = Script_GetSharedValue(0);
    int i;

    switch (page->step) {
    case STEP_START:
        if (page->stepFrame == 3) {
            if (page->startsOnList) {
                signals |= SIGNAL_TO_LIST;
                Ov006_OpenRecipeList(page);
                page->startsOnList = 0;
                page->step = STEP_LIST;
                page->stepFrame = 0;
            } else {
                Ov006_OpenRecipeMenu(page);
                page->step = STEP_MENU;
                page->stepFrame = 0;
            }
        }
        break;
    case STEP_MENU:
        if (page->stepFrame == 3) {
            Ov006_ShowRecipeText(page, 1);
        } else if (page->stepFrame == 30) {
            page->ready = 1;
            Ov006_DrawRecipeMenuHelp(page);
        }
        if (Ov006_UpdateRecipeMenu(page)) {
            if (page->toList) {
                page->step = STEP_TO_LIST;
                page->stepFrame = 0;
                signals |= SIGNAL_TO_LIST;
            } else {
                page->step = STEP_CLOSE;
                page->stepFrame = 0;
                signals |= SIGNAL_CLOSE;
            }
        }
        break;
    case STEP_TO_LIST:
        if (page->stepFrame == 10) {
            Ov006_OpenRecipeList(page);
            page->step = STEP_LIST;
            page->stepFrame = 0;
        }
        break;
    case STEP_LIST:
        if (page->stepFrame == 3) {
            Ov006_ShowRecipeText(page, 1);
        } else if (page->stepFrame == 10) {
            page->ready = 1;
        }
        if (Ov006_UpdateRecipeList(page)) {
            LoadQueue_Reset();
            if (page->leaves) {
                signals |= SIGNAL_CLOSE;
                RECIPE_PAGE_MEMORY->place.purpose = RECIPE_PAGE_MEMORY->page.purpose;
                RECIPE_PAGE_MEMORY->place.kind = RECIPE_PAGE_MEMORY->page.kind;
                RECIPE_PAGE_MEMORY->place.column = RECIPE_PAGE_MEMORY->page.column;
                RECIPE_PAGE_MEMORY->place.row = RECIPE_PAGE_MEMORY->page.row;
                signals |= SIGNAL_CLOSE;
                for (i = 0; i < RECIPE_KINDS; i++) {
                    gOv006_RecipePagePlace.places[i].row = gOv006_RecipePage.places[i].row;
                    gOv006_RecipePagePlace.places[i].first = gOv006_RecipePage.places[i].first;
                    gOv006_RecipePagePlace.places[i].count = gOv006_RecipePage.places[i].count;
                    gOv006_RecipePagePlace.places[i].flags = gOv006_RecipePage.places[i].flags;
                }
                page->step = STEP_CLOSE;
                page->stepFrame = 0;
            } else {
                page->step = STEP_TO_MENU;
                page->stepFrame = 0;
                signals |= SIGNAL_TO_MENU;
            }
        }
        break;
    case STEP_TO_MENU:
        if (page->stepFrame == 8) {
            Ov006_ShowRecipeText(page, 0);
        } else if (page->stepFrame >= 10) {
            Ov006_OpenRecipeMenu(page);
            page->step = STEP_MENU;
            page->stepFrame = 0;
        }
        break;
    case STEP_CLOSE:
        if (page->stepFrame == 12) {
            Ov006_ShowRecipeText(page, 0);
        }
        if (!Script_IsOpen(page->frame)) {
            page->frame = 0;
            page->step = STEP_DONE;
            page->stepFrame = 0;
        }
        break;
    case STEP_DONE:
        return 1;
    }
    Script_SetSharedValue(0, signals);
    page->stepFrame++;
    return 0;
}
