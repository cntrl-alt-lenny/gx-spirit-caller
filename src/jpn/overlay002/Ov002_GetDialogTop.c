#include "../game/save.h"
#include "../game/ov002_dialog.h"

int Ov002_GetDialogTop(Ov002Dialog *dialog) {
    int shiftDown;

    if (dialog->mode == PROMPT_RESULT) {
        return 0;
    }
    shiftDown = (gSave.duelLayout & 2) ? 0 : 1;
    return (shiftDown << 4) + 88 - (dialog->height << 3) / 2;
}
