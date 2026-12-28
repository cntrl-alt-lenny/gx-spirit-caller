#include "../game/ov002_buttons.h"
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct {
    void *task;
    int f4, f8, tileOffset;
    short paletteOffset;
    unsigned short f12, flags, f16;
    int f18;
    char tail[12];
} Desc;

extern char gOv002_ActionMenuCursorPath[], data_ov002_022cc6a0[], gOv002_ActionButtonPathFormat[];
extern void *data_ov002_022ca3c0[], *gOv002_ActAndOperatingPaths[];
extern int gTextPalette[];
extern void *File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(Obj *load);
extern int GraphicsLoad_Run(Desc *load);
extern void Task_Invoke(void *block);

void Ov002_InitActionMenu(Ov002ButtonPanel *self) {
    int i;

    void *task;
    Desc a;
    Desc b;
    char name[32];
    Desc c;
    Desc d;
    unsigned int j;
    int dest;
    self->current = -1;
    for (i = 0; i < 3; i++) {
        self->keys[i] = self->actions[i] = -1;
    }
    task = File_Load(gOv002_ActionMenuCursorPath, 4, 0);
    GraphicsLoad_Init((Obj *)&a);
    a.task = task;
    a.flags = (a.flags & ~0xf) | 9;
    a.tileOffset = 0x5880;
    a.paletteOffset = 0x20;
    GraphicsLoad_Run(&a);
    Task_Invoke(task);
    task = File_Load(data_ov002_022cc6a0, 4, 0);
    GraphicsLoad_Init((Obj *)&b);
    b.task = task;
    b.flags = (b.flags & ~0xf) | 9;
    b.tileOffset = 0x3b00;
    b.paletteOffset = 0xc0;
    GraphicsLoad_Run(&b);
    Task_Invoke(task);
    dest = 0x5f80;
    for (j = 0; j < 5; j++) {
        OS_SPrintf(name, gOv002_ActionButtonPathFormat, data_ov002_022ca3c0[j]);
        task = File_Load(name, 4, 0);
        GraphicsLoad_Init((Obj *)&c);
        c.task = task;
        c.flags = (c.flags & ~0xf) | 9;
        c.tileOffset = dest;
        c.paletteOffset = -1;
        GraphicsLoad_Run(&c);
        Task_Invoke(task);
        dest += 0x800;
    }
    MIi_CpuCopyFast(gTextPalette, (int *)0x050006e0, 0x20);
    for (j = 0; j < 2; j++) {
        task = File_Load(gOv002_ActAndOperatingPaths[j], 4, 0);
        GraphicsLoad_Init((Obj *)&d);
        d.flags = (d.flags & ~0xf) | 9;
        d.task = task;
        d.tileOffset = -1;
        d.flags |= 0x10;
        d.paletteOffset = (j + 2) << 9;
        GraphicsLoad_Run(&d);
        Task_Invoke(task);
    }
}
