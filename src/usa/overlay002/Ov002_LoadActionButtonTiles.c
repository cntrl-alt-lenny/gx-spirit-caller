#include <nitro/os_format.h>

typedef signed char s8;
typedef int s32;
typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct {
    void *task;
    int f4, f8, offset;
    short paletteOffset;
    unsigned short f12, flags, f16;
    unsigned int f18;
    char tail[0xc];
} Desc;
extern int GraphicsLoad_Init(Obj *load);
extern int GraphicsLoad_Run(Desc *load);
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern s8 *data_ov002_022ca3d4[];
extern s8 gOv002_ActionButtonPathFormat[];

void Ov002_LoadActionButtonTiles(void *unused, int slot, int action) {
    s8 path[0x20];
    Desc load;

    void *task;
    if (action > 10) {
        return;
    }
    OS_SPrintf(path, gOv002_ActionButtonPathFormat, data_ov002_022ca3d4[action]);
    task = File_Load(path, 4, 0);
    GraphicsLoad_Init((Obj *)&load);
    load.task = task;
    load.flags = (load.flags & ~0xf) | 9;
    load.offset = (slot << 11) + 0x4080;
    load.paletteOffset = -1;
    GraphicsLoad_Run(&load);
    Task_Invoke(task);
}
