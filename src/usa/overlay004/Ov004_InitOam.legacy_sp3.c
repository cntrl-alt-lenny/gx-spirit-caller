#include "ov004_wifi.h"

void Ov004_InitOam(void) {
    int i;

    gOv004_Oam = Ov004_AllocMemory(sizeof(OamWork), 4);
    MIi_CpuClearFast(UI_OAM_HIDDEN, gOv004_Oam, sizeof(gOv004_Oam->oam));
    for (i = 0; i < 2; i++) {
        gOv004_Oam->pools[i] = Ov004_CreateFilledPool(64, gOv004_Oam->oam[i], sizeof(UiOam));
    }
    gOv004_Oam->task = Ov004_AddTask(UI_TASKS_VBLANK, Ov004_SendOam, 0, 200);
}
