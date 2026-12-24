#include "../game/ov006_core.h"

enum { PICTURE_BUTTON, PICTURE_CHOSEN, PICTURE_PRESSED };

int Ov006_UpdateDialogButtons(Dialog *dialog) {
    void *object;
    int flags;
    int i;
    int y;
    int count;
    int x;

    i = 0;
    count = dialog->columns;
    for (; i < 2; i++) {
        int picture;

        object = Script_FindObject(dialog->script, OBJECT_SPRITE, i);
        x = dialog->x + dialog->width * 8 / 2 + (1 - count + i * 2) * DIALOG_BUTTON_STEP / 2;
        flags = 0;
        if (i < count) {
            flags |= 0x8c9;
        }
        y = dialog->y + dialog->height * 8 - 22;
        picture = i == dialog->pressed ? PICTURE_PRESSED
            : i == dialog->column ? PICTURE_CHOSEN : PICTURE_BUTTON;
        ScriptObject_SetValue(object, VALUE_X, x);
        ScriptObject_SetValue(object, VALUE_Y, y);
        ScriptObject_SetValue(object, VALUE_PRIORITY, 1);
        ScriptObject_SetValue(object, VALUE_ORDER, 0);
        ScriptObject_SetValue(object, VALUE_SPRITE, picture);
        ScriptObject_SetValue(object, VALUE_FLAGS, flags);
    }
    return 1;
}
