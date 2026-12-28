#include "../game/ov002_dialog.h"

typedef struct {
    char _pad00[0x4];
    unsigned int lo3 : 3;    /* bits[2:0] */
    unsigned int b2  : 2;    /* bits[4:3] -> tested &2 */
} Glob4F;

extern Glob4F gSave;

int Ov002_GetDialogTop(Ov002Dialog *dialog) {
    int shiftDown;

    if (dialog->mode == PROMPT_RESULT) {
        return 0;
    }
    shiftDown = (gSave.b2 & 2) ? 0 : 1;
    return (shiftDown << 4) + 88 - (dialog->height << 3) / 2;
}
