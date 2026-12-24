#include "ov004_wifi.h"

extern const u8 gOv004_SetupDialogButtonCounts[];

void Ov004_FreeSetupDialog(UiTask *task, void *arg) {
    int i;

    *(volatile u32 *)0x4000000 &= ~0xe000;
    Ov004_FreeSprite(gOv004_SetupDialog->panel);
    Ov004_FreeSprite(gOv004_SetupDialog->label);
    for (i = 0; i < gOv004_SetupDialogButtonCounts[gOv004_SetupDialog->layout]; i++) {
        if (gOv004_SetupDialog->buttons[i]) {
            Ov004_FreeSprite(gOv004_SetupDialog->buttons[i]);
        }
    }
    Ov004_FreeSpriteCanvas(gOv004_SetupDialog->canvas);
    Ov004_RemoveTask(UI_TASKS_VBLANK, task);
    Ov004_FreeAndClear(&gOv004_SetupDialog);
}
