struct Ov002ButtonPanel;
#include "../game/background_load.h"
#include <nitro/os_format.h>

typedef int s32;
extern void *File_Load(const char *path, int alignment, int group);
extern void Memory_Free(void *block);
extern char *const gOv002_ActionButtonNames[];
extern char gOv002_ActionButtonPathFormat[];

void Ov002_LoadActionButtonTiles(struct Ov002ButtonPanel *unused, int slot, int action) {
    char path[0x20];
    GraphicsLoadRequest load;

    void *task;
    if (action > 10) {
        return;
    }
    OS_SPrintf(path, gOv002_ActionButtonPathFormat, gOv002_ActionButtonNames[action]);
    task = File_Load(path, 4, 0);
    GraphicsLoad_Init(&load);
    load.file = task;
    load.flags = (load.flags & ~0xf) | 9;
    load.tileOffset = (slot << 11) + 0x4080;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    Memory_Free(task);
}
