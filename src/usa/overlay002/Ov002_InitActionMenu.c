#include "../game/background_load.h"
#include "../game/ov002_buttons.h"
#include <nitro/mi.h>
#include <nitro/os_format.h>


extern char gOv002_ActionMenuCursorPath[], data_ov002_022cc6a0[], gOv002_ActionButtonPathFormat[];
extern void *data_ov002_022ca3c0[], *gOv002_ActAndOperatingPaths[];
extern int gTextPalette[];
extern void *File_Load(const char *path, int alignment, int group);
extern void Task_Invoke(void *block);

void Ov002_InitActionMenu(Ov002ButtonPanel *self) {
    int i;

    void *task;
    GraphicsLoadRequest a;
    GraphicsLoadRequest b;
    char name[32];
    GraphicsLoadRequest c;
    GraphicsLoadRequest d;
    unsigned int j;
    int dest;
    self->current = -1;
    for (i = 0; i < 3; i++) {
        self->keys[i] = self->actions[i] = -1;
    }
    task = File_Load(gOv002_ActionMenuCursorPath, 4, 0);
    GraphicsLoad_Init(&a);
    a.file = task;
    a.flags = (a.flags & ~0xf) | 9;
    a.tileOffset = 0x5880;
    a.paletteOffset = 0x20;
    GraphicsLoad_Run(&a);
    Task_Invoke(task);
    task = File_Load(data_ov002_022cc6a0, 4, 0);
    GraphicsLoad_Init(&b);
    b.file = task;
    b.flags = (b.flags & ~0xf) | 9;
    b.tileOffset = 0x3b00;
    b.paletteOffset = 0xc0;
    GraphicsLoad_Run(&b);
    Task_Invoke(task);
    dest = 0x5f80;
    for (j = 0; j < 5; j++) {
        OS_SPrintf(name, gOv002_ActionButtonPathFormat, data_ov002_022ca3c0[j]);
        task = File_Load(name, 4, 0);
        GraphicsLoad_Init(&c);
        c.file = task;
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
        GraphicsLoad_Init(&d);
        d.flags = (d.flags & ~0xf) | 9;
        d.file = task;
        d.tileOffset = -1;
        d.flags |= 0x10;
        d.paletteOffset = (j + 2) << 9;
        GraphicsLoad_Run(&d);
        Task_Invoke(task);
    }
}
