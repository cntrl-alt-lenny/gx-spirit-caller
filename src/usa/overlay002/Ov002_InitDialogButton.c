#include "../game/background_load.h"
#include "../game/ov002_dialog.h"

#include <nitro/os_format.h>

extern char gOv002_DialogButtonPathFormat[];
extern struct { char *name; int pad; } gOv002_DialogButtonNames[];
extern void *File_Load(const char *path, int alignment, int group);
extern void Task_Invoke(void *block);


void Ov002_InitDialogButton(Ov002DialogButton *button, int x, int y, int label, int tiles,
        int value) {
    char path[0x20];
    GraphicsLoadRequest cfg;
    struct GraphicsFile *file;

    button->active = 1;
    button->pressTicks = 0;
    button->highlight = 0;
    button->value = value;
    button->pressTicks = 0;
    button->x = x;
    button->y = y;
    button->label = label;
    button->tiles = tiles;
    if (label == DIALOG_PHASE_BUTTON) {
        return;
    }
    OS_SPrintf(path, gOv002_DialogButtonPathFormat, gOv002_DialogButtonNames[label].name);
    GraphicsLoad_Init(&cfg);
    file = File_Load(path, 4, 0);
    cfg.file = file;
    cfg.flags = (cfg.flags & ~0xf) | (((unsigned short)(label >= DIALOG_PREVIOUS ? 7 : 8)) & 0xf);
    cfg.map = -1;
    cfg.tileOffset = tiles;
    cfg.paletteOffset = cfg.map;
    GraphicsLoad_Run(&cfg);
    Task_Invoke(cfg.file);
}
