#include "../game/ov006_core.h"

/* Pen and keys. Returns 1 when the player has chosen an item or gone back. */
int Ov006_UpdatePopup(Popup *popup) {
    int pressed = gKeys.pressed;
    int repeated = gKeys.repeated;
    Touched touched;
    int x;
    int y;
    int isOpen;

    isOpen = IsPopupOpen(popup);
    if (isOpen == 0) {
        return 1;
    }
    if (Touch_IsHeld() || Touch_IsReleased()) {
        Touch_GetPoint(&x, &y);
        Ov006_FindTouchedPopupItem(popup, x, y, &touched);
        if (Touch_IsPressed()) {
            popup->touched.kind = touched.kind;
            popup->touched.a = touched.a;
            popup->touched.b = touched.b;
        } else if (Touch_IsReleased()) {
            int isSame = 0;
            int isSameColumn = 0;

            if (touched.kind == popup->touched.kind && touched.a == popup->touched.a) {
                isSameColumn = 1;
            }
            if (isSameColumn && touched.b == popup->touched.b) {
                isSame = 1;
            }
            if (isSame) {
                int choice;
                int isPossible;

                if (touched.kind == TOUCH_ITEM) {
                    choice = Ov006_GetPopupChoice(popup, popup->column, popup->row);
                    isPossible = choice >= 0;
                } else {
                    choice = -1;
                    isPossible = 1;
                }
                PLAY_SOUND(isPossible ? (choice >= 0 ? SOUND_DECIDE : SOUND_CANCEL)
                    : SOUND_UNABLE);
                if (isPossible) {
                    popup->choice = choice;
                    switch (popup->menu) {
                    case MENU_RELATED_CARD:
                        popup->from = popup->row == 1 ? LIST_DECK
                            : popup->row == 2 ? LIST_SIDE : LIST_TRUNK;
                        break;
                    case MENU_RELATED_FUSION_CARD:
                        popup->from = popup->row == 1 ? LIST_FUSION : LIST_TRUNK;
                        break;
                    }
                    return 1;
                }
            }
        }
        if (touched.kind == TOUCH_ITEM) {
            popup->column = touched.a;
            popup->row = touched.b;
        }
        if (popup->column != popup->oldColumn || popup->row != popup->oldRow) {
            popup->redrawHelp = 1;
        }
    } else if (pressed & KEY_A) {
        int choice = Ov006_GetPopupChoice(popup, popup->column, popup->row);

        if (choice >= 0) {
            PLAY_SOUND(SOUND_DECIDE);
            popup->choice = choice;
            switch (popup->menu) {
            case MENU_RELATED_CARD:
                popup->from = popup->row == 1 ? LIST_DECK
                    : popup->row == 2 ? LIST_SIDE : LIST_TRUNK;
                break;
            case MENU_RELATED_FUSION_CARD:
                popup->from = popup->row == 1 ? LIST_FUSION : LIST_TRUNK;
                break;
            }
            return 1;
        } else {
            PLAY_SOUND(SOUND_UNABLE);
        }
    } else if (pressed & KEY_B) {
        PLAY_SOUND(SOUND_CANCEL);
        popup->choice = -1;
        return 1;
    } else if (repeated & KEY_CROSS) {
        if (repeated & KEY_UP) {
            if (--popup->row < 0) {
                popup->row = popup->rows - 1;
            }
        } else if (repeated & KEY_DOWN) {
            if (++popup->row >= popup->rows) {
                popup->row = 0;
            }
        } else if (repeated & KEY_LEFT) {
            if (--popup->column < 0) {
                popup->column = popup->columns - 1;
            }
        } else if (repeated & KEY_RIGHT) {
            if (++popup->column >= popup->columns) {
                popup->column = 0;
            }
        }
        if (popup->column != popup->oldColumn || popup->row != popup->oldRow) {
            PLAY_SOUND(SOUND_CURSOR);
            popup->redrawHelp = 1;
        }
    }
    if (popup->redrawHelp) {
        Ov006_DrawPopupHelp(popup);
        popup->oldColumn = popup->column;
        popup->oldRow = popup->row;
        popup->redrawHelp = 0;
    }
    Ov006_UpdatePopupCursor(popup);
    return 0;
}
