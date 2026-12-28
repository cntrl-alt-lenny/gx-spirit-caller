#include "../game/ov002_dialog.h"

#include <nitro/os_format.h>

extern char gOv002_DialogButtonPathFormat[];
extern struct { char *name; int pad; } gOv002_DialogButtonNames[];
extern void *File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(void *load);
extern int GraphicsLoad_Run(void *load);
extern void Task_Invoke(void *block);

typedef struct {
    struct GraphicsFile *file;
    int f4;
    int f8;
    int fc;
    unsigned short f10;
    unsigned short pad12;
    unsigned short f14;
    unsigned short pad16;
    char gap18[0x10];
} LoadRequest;

void Ov002_InitDialogButton(Ov002DialogButton *button, int x, int y, int label, int tiles,
        int value) {
    char path[0x20];
    LoadRequest cfg;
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
    cfg.f14 = (cfg.f14 & ~0xf) | (((unsigned short)(label >= DIALOG_PREVIOUS ? 7 : 8)) & 0xf);
    cfg.f8 = -1;
    cfg.fc = tiles;
    cfg.f10 = cfg.f8;
    GraphicsLoad_Run(&cfg);
    Task_Invoke(cfg.file);
}
