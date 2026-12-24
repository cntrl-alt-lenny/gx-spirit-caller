#include "../game/ov006_core.h"

/* Pen and keys. Returns 1 when the player has answered, or when the time of the dialog is up. */
int Ov006_UpdateDialog(Dialog *dialog) {
    int x;
    int y;
    DialogTouch touched;
    u16 pressed = gKeys.pressed;
    u16 repeated = gKeys.repeated;
    DialogLayout *layout;

    if (!IsDialogOpen(dialog)) {
        return 1;
    }
    dialog->pressed = NO_BUTTON;
    if (gSave.language == LANGUAGE_JAPANESE) {
        layout = &gOv006_DialogsJapanese[dialog->number];
    } else {
        layout = &gOv006_Dialogs[dialog->number];
    }
    if (layout->frames > 0 && ++dialog->frame >= layout->frames) {
        if (layout->buttons != DIALOG_NO_BUTTONS) {
            PLAY_SOUND(SOUND_CANCEL);
        }
        dialog->answer = -1;
        return 1;
    }
    if (Touch_IsHeld() || Touch_IsReleased()) {
        Touch_GetPoint(&x, &y);
        Ov006_FindTouchedDialogButton(dialog, x, y, &touched);
        if (Touch_IsPressed()) {
            dialog->touched.kind = touched.kind;
            dialog->touched.button = touched.button;
        } else if (Touch_IsReleased()
            && (u32)(touched.kind == dialog->touched.kind
                && touched.button == dialog->touched.button) > 0
            && touched.kind == TOUCH_BUTTON) {
            PLAY_SOUND(SOUND_DECIDE);
            dialog->answer = touched.button;
            return 1;
        }
        if (touched.kind == TOUCH_BUTTON) {
            dialog->column = touched.button;
            dialog->row = 0;
            dialog->pressed = touched.button;
        }
        if (dialog->column != dialog->oldColumn || dialog->row != dialog->oldRow) {
            PLAY_SOUND(SOUND_CURSOR);
        }
    } else if (pressed & KEY_A) {
        PLAY_SOUND(SOUND_DECIDE);
        dialog->answer = dialog->column;
        return 1;
    } else if (pressed & KEY_B) {
        PLAY_SOUND(SOUND_CANCEL);
        dialog->answer = -1;
        return 1;
    } else if (repeated & KEY_CROSS) {
        if ((repeated & KEY_UP) && dialog->rows > 0) {
            if (--dialog->row < 0) {
                dialog->row = dialog->rows - 1;
            }
        } else if ((repeated & KEY_DOWN) && dialog->rows > 0) {
            if (++dialog->row >= dialog->rows) {
                dialog->row = 0;
            }
        } else if ((repeated & KEY_LEFT) && dialog->columns > 0) {
            if (--dialog->column < 0) {
                dialog->column = dialog->columns - 1;
            }
        } else if ((repeated & KEY_RIGHT) && dialog->columns > 0) {
            if (++dialog->column >= dialog->columns) {
                dialog->column = 0;
            }
        }
        if (dialog->column != dialog->oldColumn || dialog->row != dialog->oldRow) {
            PLAY_SOUND(SOUND_CURSOR);
        }
    }
    dialog->oldColumn = dialog->column;
    dialog->oldRow = dialog->row;
    Ov006_UpdateDialogButtons(dialog);
    return 0;
}
