#include "ov004_wifi.h"

void Ov004_FreeNumberPad(UiTask *task, void *arg) {
    int i;

    Ov004_RemoveTask(UI_TASKS_FRAME, task);
    for (i = 0; i < 4; i++) {
        Ov004_FreeSprite(gOv004_NumberPad->rows[i]);
        Ov004_FreeSpriteCanvas(gOv004_NumberPad->canvases[i]);
    }
    for (i = 0; i < 2; i++) {
        Ov004_FreeSprite(gOv004_NumberPad->wideKeys[i]);
    }
    for (i = 0; i < 2; i++) {
        Ov004_FreeOamEntry(gOv004_NumberPad->smallKeys[i]);
    }
    for (i = 0; i < 10; i++) {
        Ov004_FreeOamEntry(gOv004_NumberPad->digits[i]);
    }
    Ov004_FreeAndClear(&gOv004_NumberPad);
}
