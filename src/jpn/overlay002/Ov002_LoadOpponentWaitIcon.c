#include "game/ov002_status.h"
#include <nitro/os_format.h>

enum { SUB_SPRITES = 9 };           /* LAYER_DB_OBJ of scene2d.h */

extern char gOv002_OpponentWaitIconPath[];
extern void *File_Load(const char *path, int alignment, int group);
extern int GraphicsLoad_Init(Ov002StatusLoad *load);
extern int GraphicsLoad_Run(Ov002StatusLoad *load);
extern void Task_Invoke(void *block);

void Ov002_LoadOpponentWaitIcon(void *unusedBoard) {
    char path[32];
    Ov002StatusLoad load;
    void *file;

    OS_SPrintf(path, gOv002_OpponentWaitIconPath);
    file = File_Load(path, 4, 0);
    GraphicsLoad_Init(&load);
    load.file = file;
    load.flags = (load.flags & ~0xf) | SUB_SPRITES;
    load.offset = 0xc980;
    load.unk10 = -1;                /* no palette */
    GraphicsLoad_Run(&load);
    Task_Invoke(file);
}
