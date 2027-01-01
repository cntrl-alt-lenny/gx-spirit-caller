#include "ov004_wifi.h"
#include "game/hw_registers.h"

void Ov004_FreeSetupDialog(UiTask *task, void *arg) {
    int i;

    REG_DISPCNT &= ~0xe000;
    Ov004_FreeSprite(gOv004_SetupDialog->panel);
    Ov004_FreeSprite(gOv004_SetupDialog->label);
    for (i = 0; i < gOv004_SetupDialogButtonCounts.values[gOv004_SetupDialog->layout]; i++) {
        if (gOv004_SetupDialog->buttons[i]) {
            Ov004_FreeSprite(gOv004_SetupDialog->buttons[i]);
        }
    }
    Ov004_FreeSpriteCanvas(gOv004_SetupDialog->canvas);
    Ov004_RemoveTask(UI_TASKS_VBLANK, task);
    Ov004_FreeAndClear(&gOv004_SetupDialog);
}
