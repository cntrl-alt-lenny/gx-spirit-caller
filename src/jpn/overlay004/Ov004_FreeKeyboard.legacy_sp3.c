#include "ov004_wifi.h"

void Ov004_FreeKeyboard(UiTask *task, void *arg) {
    int i;
    int j;

    Ov004_RemoveTask(UI_TASKS_FRAME, task);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            Ov004_FreeSpriteCanvas(gOv004_Keyboard->canvases[i][j]);
            if (i == 0) {
                Ov004_FreeSprite(gOv004_Keyboard->rows[j]);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        Ov004_FreeSprite(gOv004_Keyboard->buttons[i]);
    }
    for (i = 0; i < 4; i++) {
        Ov004_FreeOamEntry(gOv004_Keyboard->functionKeys[i]);
    }
    for (i = 0; i < 47; i++) {
        Ov004_FreeOamEntry(gOv004_Keyboard->keys[i]);
    }
    Ov004_FreeAndClear(&gOv004_Keyboard);
}
