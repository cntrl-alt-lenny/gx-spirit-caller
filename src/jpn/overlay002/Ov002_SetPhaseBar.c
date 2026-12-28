#include "../game/ov002_buttons.h"
#include <nitro/gx_load.h>

extern void *File_Load(const char *path, int alignment, int group);
struct GraphicsFile;
extern char *GraphicsFile_GetSpriteTiles(struct GraphicsFile *file);
extern void Task_Invoke(void *block);
extern char gOv002_DuelInfo[];
extern char gOv002_PlayerPhaseBarPath[];
extern char gOv002_OpponentPhaseBarPath[];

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
    void *ptr = (bar->player == *(int *)(gOv002_DuelInfo + 4)) ? (void *)gOv002_PlayerPhaseBarPath :
            (void *)gOv002_OpponentPhaseBarPath;
    struct GraphicsFile *file = File_Load(ptr, 4, 0);
    char *base = GraphicsFile_GetSpriteTiles(file);

    GXS_LoadOBJ(base + phase * 0x400, 0x2c00, 0x400);
    Task_Invoke(file);
}
