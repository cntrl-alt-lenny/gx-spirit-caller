#include "../game/ov002_dialog.h"

extern void Touch_GetPoint(int *out_a, int *out_b);
extern void Touch_GetStartPoint(int *out_a, int *out_b);
extern int Ov002_GetDialogTop(Ov002Dialog *dialog);

int Ov002_HitTestDialog(Ov002Dialog *dialog, int currentPoint) {
    int x, y;
    int rows, top;

    if (currentPoint) {
        Touch_GetPoint(&x, &y);
    } else {
        Touch_GetStartPoint(&x, &y);
    }
    rows = dialog->height;
    top = Ov002_GetDialogTop(dialog);
    if (dialog->mode < 0) {
        return (x >= 16 && x < 240) && (y >= top && y < top + (rows << 3) - 6);
    }
    if (dialog->mode == PROMPT_RESULT) {
        return x >= 16 && x < 240;
    }
    return (x >= 16 && x < 240) && (y >= top && y < top + (rows << 3));
}
