#include "../game/ov002_buttons.h"
#include <nitro/gx_load.h>

extern int File_Load(void *path, int alignment, int group);
extern int GraphicsFile_GetSpriteTiles(void *file);
extern void Task_Invoke(int block);
extern char data_ov002_022cd65c[];
extern char data_ov002_022cc6d8[];
extern char data_ov002_022cc6f4[];

void Ov002_SetPhaseBar(Ov002PhaseBar *bar, int player, int phase) {
    if (bar->player != player) {
        int initial = (bar->player < 0) ? 1 : 0;
        bar->scale = 0x100 - (initial << 7);
        bar->player = player;
        bar->phase = PHASE_BAR_NONE;
    }
    if (bar->phase == phase) {
        return;
    }
    bar->phase = phase;
    if (phase == PHASE_BAR_NONE) {
        return;
    }
    void *ptr = (bar->player == *(int *)(data_ov002_022cd65c + 4)) ? (void *)data_ov002_022cc6d8 :
            (void *)data_ov002_022cc6f4;
    int file = File_Load(ptr, 4, 0);
    int base = GraphicsFile_GetSpriteTiles(file);

    GXS_LoadOBJ(base + phase * 0x400, 0x2c00, 0x400);
    Task_Invoke(file);
}
