#include "../game/ov002_buttons.h"
#include "../game/scene2d.h"

extern char gOv002_PhaseBaseGraphicsPath[];

void Ov002_InitPhaseBar(Ov002PhaseBar *bar) {
    GraphicsLoadRequest load;
    void *file;

    bar->phase = PHASE_BAR_NONE;
    file = File_Load(gOv002_PhaseBaseGraphicsPath, 4, 0);
    GraphicsLoad_Init(&load);
    load.layer = LAYER_DB_OBJ;
    load.file = file;
    load.tileOffset = 0x1400;
    load.useExtendedPalette = 1;
    load.paletteOffset = 0x200;
    GraphicsLoad_Run(&load);
    Memory_Free(file);
}
