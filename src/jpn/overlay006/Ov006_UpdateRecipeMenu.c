#include "../game/ov006_core.h"

/* Returns 1 when the menu ends: with toList for the list, else with a result. */
int Ov006_UpdateRecipeMenu(RecipePage *page) {
    Dialog *dialog = &gOv006_Dialog;
    u16 pressed = gKeys.pressed;
    u16 repeated = gKeys.repeated;
    int oldColumn;
    int oldRow;
    int x;
    int y;
    Touched touched;

    page->button = NO_BUTTON;
    oldColumn = page->column;
    oldRow = page->row;
    if (page->request.kind != RECIPE_REQUEST_NONE) {
        if (Ov006_RunRecipeRequest(page)) {
            page->toList = 0;
            page->result = RECIPE_RESULT_BACK;
            return 1;
        }
    } else if (IsDialogOpen(dialog)) {
        if (Ov006_UpdateDialog(dialog)) {
            int answer = dialog->answer;
            int number = dialog->number;

            if (answer == 0) {
                switch (number) {
                case DIALOG_EMPTY_DECK:
                    page->request.kind = RECIPE_REQUEST_EMPTY_DECK;
                    break;
                case DIALOG_RESET_DECK:
                    page->request.kind = RECIPE_REQUEST_RESET_DECK;
                    break;
                }
            }
            Ov006_CloseDialog(dialog);
        }
    } else if (page->ready != 0) {
        if (Touch_IsHeld() || Touch_IsReleased()) {
            Touch_GetPoint(&x, &y);
            Ov006_FindTouchedInRecipeMenu(page, x, y, &touched);
            if (Touch_IsPressed()) {
                page->touched.kind = touched.kind;
                {
                    unsigned long long both = touched.both;

                    page->touched.a = (int)both;
                    page->touched.b = (int)(both >> 32);
                }
            } else if (Touch_IsReleased()) {
                if (touched.kind == TOUCH_BUTTON) {
                    if (IsSameTouch(&touched, &page->touched)) {
                        if (touched.a == DECK_MENU_BACK) {
                            PLAY_SOUND(SOUND_RETURN);
                            page->toList = 0;
                            page->result = RECIPE_RESULT_BACK;
                            return 1;
                        } else {
                            if (Ov006_PressRecipeMenuButton(page)) {
                                return 1;
                            }
                        }
                    }
                }
            }
            if (touched.kind == TOUCH_BUTTON) {
                int button = touched.a;

                page->button = button;
                if (button >= DECK_MENU_SAVE && button <= DECK_MENU_NAME_DECK) {
                    MenuButton *menuButton = &gOv006_RecipeMenuButtons[button];

                    page->column = menuButton->column;
                    page->row = menuButton->row;
                }
                if (!(page->column == oldColumn && page->row == oldRow)) {
                    PLAY_SOUND(SOUND_CURSOR);
                    Ov006_DrawRecipeMenuHelp(page);
                }
            }
        } else {
            if (pressed & KEY_A) {
                if (Ov006_PressRecipeMenuButton(page)) {
                    return 1;
                }
            } else if (pressed & KEY_B) {
                PLAY_SOUND(SOUND_RETURN);
                page->result = RECIPE_RESULT_BACK;
                page->toList = 0;
                return 1;
            } else if (repeated & KEY_CROSS) {
                int right = 0;
                int down = 0;
                int extraRight = 0;
                int extraDown = 0;

                if (repeated & KEY_UP) {
                    down = -1;
                } else if (repeated & KEY_DOWN) {
                    down = 1;
                    if (page->column == 3 && page->row == 0) {
                        extraRight = -1;        /* there is no button below */
                    }
                } else if (repeated & KEY_LEFT) {
                    right = -1;
                } else if (repeated & KEY_RIGHT) {
                    right = 1;
                }
                do {
                    page->column += right + extraRight;
                    page->row += down + extraDown;
                    extraRight = 0;
                    extraDown = 0;
                    if (page->column < 0) {
                        page->column = DECK_MENU_COLUMNS - 1;
                    } else if (page->column >= DECK_MENU_COLUMNS) {
                        page->column = 0;
                    }
                    if (page->row < 0) {
                        page->row = DECK_MENU_ROWS - 1;
                    } else if (page->row >= DECK_MENU_ROWS) {
                        page->row = 0;
                    }
                } while (page->column < 0 || page->column >= DECK_MENU_COLUMNS || page->row < 0
                    || page->row >= DECK_MENU_ROWS || (page->column == 3 && page->row == 1));
                if (!(page->column == oldColumn && page->row == oldRow)) {
                    PLAY_SOUND(SOUND_CURSOR);
                    Ov006_DrawRecipeMenuHelp(page);
                }
            }
        }
    }
    Ov006_UpdateRecipeMenuCursor(page);
    Ov006_UpdateRecipeMenuButtons(page);
    Ov006_UpdateSignalStrength(page);
    return 0;
}
