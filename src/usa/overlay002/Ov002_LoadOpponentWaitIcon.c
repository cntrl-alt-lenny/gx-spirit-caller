struct Ov002BoardView;
#include "../game/background_load.h"
#include "../game/ov002_status.h"
#include <nitro/os_format.h>

enum { SUB_SPRITES = 9 };           /* LAYER_DB_OBJ of scene2d.h */

extern char gOv002_OpponentWaitIconPath[];
extern void *File_Load(const char *path, int alignment, int group);
extern void Memory_Free(void *block);

void Ov002_LoadOpponentWaitIcon(struct Ov002BoardView *unusedBoard) {
    char path[32];
    GraphicsLoadRequest load;
    void *file;

    OS_SPrintf(path, gOv002_OpponentWaitIconPath);
    file = File_Load(path, 4, 0);
    GraphicsLoad_Init(&load);
    load.file = file;
    load.flags = (load.flags & ~0xf) | SUB_SPRITES;
    load.tileOffset = 0xc980;
    load.paletteOffset = -1;                /* no palette */
    GraphicsLoad_Run(&load);
    Memory_Free(file);
}
