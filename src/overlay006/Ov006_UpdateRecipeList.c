#include "game/ov006_core.h"

#define CLOSING_FRAMES 50           /* for which the changed list stays */

/* Returns 1 when the list ends: with leaves for the whole page, else the menu comes back. */
int Ov006_UpdateRecipeList(RecipePage *page) {
    ScrollBar *scrollBar;
    int keys = gKeys.pressed;
    int repeated = gKeys.repeated;
    int newRows = 0;
    int newRecipe = 0;
    CardStore *store;
    Dialog *dialog;

    scrollBar = &gOv005_ScrollBar;
    store = &gOv006_CardStore;
    dialog = &gOv006_Dialog;
    page->button = NO_BUTTON;
    if (page->request.kind) {
        if (Ov006_RunRecipeRequest(page)) {
            if (page->isClosing) {
                newRows = 1;
                newRecipe = newRows;
            } else {
                return 1;
            }
        }
    } else if (page->isClosing) {
        if (++page->closingFrame >= CLOSING_FRAMES) {
            return 1;
        }
    } else if (IsDialogOpen(dialog)) {
        if (Ov006_UpdateDialog(dialog)) {
            int answer = dialog->answer;
            int number = dialog->number;

            if (answer == 0) {
                switch (number) {
                case DIALOG_OVERWRITE_RECIPE:
                case DIALOG_SAVE_RECIPE:
                    page->request.kind = RECIPE_REQUEST_SAVE;
                    break;
                case DIALOG_READ_RECIPE:
                    page->request.kind = RECIPE_REQUEST_READ;
                    break;
                case DIALOG_DELETE_RECIPE:
                    page->request.kind = RECIPE_REQUEST_DELETE;
                    break;
                case DIALOG_SEND_RECIPE:
                    page->request.kind = RECIPE_REQUEST_CHOOSE;
                    break;
                case DIALOG_LEAVE_UNSAVED:
                    page->result = RECIPE_RESULT_NONE;
                    page->leaves = 1;
                    Ov006_RestoreDeck(store);
                    Ov006_CloseDialog(dialog);
                    return 1;
                }
            }
            Ov006_CloseDialog(dialog);
        }
    } else if (page->ready) {
        if (Touch_IsHeld() || Touch_IsReleased()) {
            int x;
            int y;
            Touched touched;
            ListPlace *place;

            Touch_GetPoint(&x, &y);
            place = &page->places[page->kind];
            if (place->scrolls) {
                int first = place->first;

                Ov005_UpdateScrollBar(scrollBar);
                place->first = scrollBar->value;
                place->row = scrollBar->offset;
                if (place->first != first) {
                    newRows = 1;
                }
                if (scrollBar->action) {
                    goto updateRecipeDisplay;
                }
            }
            Ov006_FindTouchedInRecipeList(page, x, y, &touched);
            if (Touch_IsPressed()) {
                page->touched.kind = touched.kind;
                {
                    unsigned long long both = touched.both;

                    page->touched.a = (int)both;
                    page->touched.b = (int)(both >> 32);
                }
                page->touchedNumber = CHOSEN_RECIPE(page);
            } else if (Touch_IsReleased()) {
                int isSame = 0;
                int kind = touched.kind;

                if (kind == page->touched.kind) {
                    if (touched.both == page->touched.both) {
                        isSame = 1;
                    }
                }
                if (isSame) {
                    if (kind == TOUCH_BUTTON) {
                        switch (touched.a) {
                        case RECIPE_BUTTON_BACK:
                            if (page->purpose == RECIPES_TO_VIEW
                                || page->purpose == RECIPES_TO_SEND) {
                                page->result = RECIPE_RESULT_NONE;
                                page->leaves = 1;
                            } else if (page->purpose == RECIPES_RECEIVED) {
                                PLAY_SOUND(SOUND_DECIDE2);
                                page->request.kind = RECIPE_REQUEST_DIALOG;
                                page->request.a = DIALOG_LEAVE_UNSAVED;
                                page->request.b = 0;
                                goto updateRecipeDisplay;
                            }
                            PLAY_SOUND(SOUND_RETURN);
                            Ov006_RestoreDeck(store);
                            return 1;
                        case RECIPE_BUTTON_SHOW: {
                            RecipeKind kind = GetRecipeKind(page);

                            if (Ov006_HasRecipe(store, kind, CHOSEN_RECIPE(page), 0)) {
                                PLAY_SOUND(SOUND_DECIDE);
                                Ov006_RestoreDeck(store);
                                page->result = RECIPE_RESULT_SHOW;
                                kind = GetRecipeKind(page);
                                page->chosen = RECIPE_CHOICE(kind, CHOSEN_RECIPE(page));
                                page->leaves = 1;
                                return 1;
                            } else {
                                PLAY_SOUND(SOUND_UNABLE);
                            }
                            break;
                        }
                        }
                    } else if (kind == TOUCH_ROW) {
                        if (page->touchedNumber == CHOSEN_RECIPE(page)) {
                            if (Ov006_ChooseRecipe(page)) {
                                Ov006_RestoreDeck(store);
                                return 1;
                            }
                        }
                    } else if (kind == TOUCH_TAB) {
                        int old = page->kind;

                        page->kind = touched.a;
                        if (page->kind != old) {
                            PLAY_SOUND(SOUND_TAB);
                            Ov006_UpdateRecipeBackground(page);
                            Ov006_UpdateRecipeButtons(page, 0, 1, 0);
                            Ov006_DrawRecipeTabNames(page);
                            Ov006_SetUpRecipeScrollBar(page);
                            newRows = 1;
                            newRecipe = newRows;
                        }
                    }
                }
            }
            switch (touched.kind) {
            case TOUCH_BUTTON:
                page->button = touched.a;
                break;
            case TOUCH_ROW:
                if (touched.a != place->row) {
                    PLAY_SOUND(SOUND_CURSOR);
                    newRecipe = 1;
                }
                place->row = touched.a;
                break;
            }
        /* The same with the keys: A chooses, B goes back, X shows, L and R change the tab. */
        } else if (keys & KEY_A) {
            if (Ov006_ChooseRecipe(page)) {
                Ov006_RestoreDeck(store);
                return 1;
            }
        } else if (keys & KEY_B) {
            if (page->purpose == RECIPES_TO_VIEW || page->purpose == RECIPES_TO_SEND) {
                page->result = RECIPE_RESULT_NONE;
                page->leaves = 1;
            } else if (page->purpose == RECIPES_RECEIVED) {
                PLAY_SOUND(SOUND_DECIDE2);
                page->request.kind = RECIPE_REQUEST_DIALOG;
                page->request.a = DIALOG_LEAVE_UNSAVED;
                page->request.b = 0;
                goto updateRecipeDisplay;
            }
            PLAY_SOUND(SOUND_RETURN);
            Ov006_RestoreDeck(store);
            return 1;
        } else if (keys & KEY_X) {
            RecipeKind kind = GetRecipeKind(page);

            if (Ov006_HasRecipe(store, kind, CHOSEN_RECIPE(page), 0)) {
                PLAY_SOUND(SOUND_DECIDE);
                Ov006_RestoreDeck(store);
                page->result = RECIPE_RESULT_SHOW;
                kind = GetRecipeKind(page);
                page->chosen = RECIPE_CHOICE(kind, CHOSEN_RECIPE(page));
                page->leaves = 1;
                return 1;
            } else {
                PLAY_SOUND(SOUND_UNABLE);
            }
        } else if (keys & (KEY_L | KEY_R)) {
            int tabs = (gOv006_RecipePageKinds[page->purpose].shows == SHOWS_BOTH) ? 2 : 1;
            int old = page->kind;

            if (keys & KEY_L) {
                if (--page->kind < 0) {
                    page->kind = tabs - 1;
                }
            } else {
                if (++page->kind >= tabs) {
                    page->kind = 0;
                }
            }
            if (page->kind != old) {
                PLAY_SOUND(SOUND_TAB);
                Ov006_UpdateRecipeBackground(page);
                Ov006_UpdateRecipeButtons(page, 0, 1, 0);
                Ov006_DrawRecipeTabNames(page);
                Ov006_SetUpRecipeScrollBar(page);
                newRows = 1;
                newRecipe = newRows;
            }
        } else if (repeated & KEY_CROSS) {
            ListPlace *place = &page->places[page->kind];
            ListPlace old = *place;

            newRows = Ov006_BringRecipeIntoView(page);
            if (repeated & KEY_UP) {
                if (place->scrolls) {
                    /* a held key stops at the first row */
                    if (place->first != 0 || place->row != 0 || (keys & KEY_UP)) {
                        if (--place->row < 0) {
                            if (place->first == 0) {
                                place->first = place->count - RECIPE_ROWS;
                                place->row = RECIPE_ROWS - 1;
                            } else {
                                --place->first;
                                ++place->row;
                            }
                            newRows = 1;
                        }
                    }
                } else {
                    if (--place->row < 0) {
                        place->row = place->count == 0 ? 0 : place->count - 1;
                    }
                }
            } else if (repeated & KEY_DOWN) {
                if (place->scrolls) {
                    if (place->first < place->count - RECIPE_ROWS || place->row != RECIPE_ROWS - 1
                        || (keys & KEY_DOWN)) {
                        if (++place->row >= RECIPE_ROWS) {
                            if (place->first >= place->count - RECIPE_ROWS) {
                                place->first = 0;
                                place->row = 0;
                            } else {
                                ++place->first;
                                --place->row;
                            }
                            newRows = 1;
                        }
                    }
                } else {
                    if (++place->row >= place->count) {
                        place->row = 0;
                    }
                }
            } else if (repeated & KEY_LEFT) {
                if (!place->scrolls) {
                    place->row = 0;
                } else if (place->first == 0) {
                    place->row = 0;
                } else {
                    if ((place->first -= RECIPE_ROWS) < 0) {
                        place->first = 0;
                    }
                    newRows = 1;
                }
            } else if (repeated & KEY_RIGHT) {
                if (!place->scrolls) {
                    place->row = place->count == 0 ? 0 : place->count - 1;
                } else if (place->first >= place->count - RECIPE_ROWS) {
                    place->row = RECIPE_ROWS - 1;
                } else {
                    place->first += RECIPE_ROWS;
                    newRows = 1;
                    if (place->first >= place->count - RECIPE_ROWS) {
                        place->first = place->count - RECIPE_ROWS;
                    }
                }
            }
            if (place->row != old.row || place->first != old.first) {
                PLAY_SOUND(SOUND_CURSOR);
                newRecipe = 1;
            }
        }
    }
updateRecipeDisplay:
    {
        ListPlace *place = &page->places[page->kind];

        if (place->scrolls) {
            scrollBar->value = place->first;
            scrollBar->max = place->count - RECIPE_ROWS;
            scrollBar->offset = place->row;
        }
    }
    Ov006_UpdateRecipeCursor(page);
    Ov006_UpdateRecipeButtons(page, 1, 0, 1);
    Ov006_UpdateRecipePercents(page);
    Ov006_UpdateSignalStrength(page);
    if (newRows) {
        Ov006_DrawRecipeNames(page);
    }
    if (newRecipe) {
        Ov006_DrawRecipeSource(page);
        Ov006_UpdateRecipeCards(page, 1);
    }
    return 0;
}
