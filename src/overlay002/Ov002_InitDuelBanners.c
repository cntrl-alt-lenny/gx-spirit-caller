#include "game/ov002_banner.h"

typedef struct {
    void *task;
    int unk4;
    int unk8;
    int offset;
    unsigned short paletteOffset;
    unsigned short unk12;
    unsigned short flags;
    unsigned short unk16;
    unsigned int bankFlags;
    unsigned int a : 8;
    unsigned int b : 8;
    unsigned char pad[8];
} Obj;
extern int GraphicsLoad_Init(Obj *load);
extern int GraphicsLoad_Run(Obj *load);
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern char data_ov002_022cbe40[];
extern char data_ov002_022cbe58[];

void Ov002_InitDuelBanners(Ov002Banner *banner) {
    Obj background;
    Obj sprites;

    void *task;
    banner->mode = BANNER_NONE;
    banner->index = 0;
    banner->step = 0;
    task = File_Load(data_ov002_022cbe40, 4, 0);
    GraphicsLoad_Init(&background);
    background.task = task;
    background.unk8 = -1;
    background.offset = -1;
    background.flags = (background.flags & ~0xf) | 7;
    background.flags |= 0x10;
    background.bankFlags = (background.bankFlags & ~0x1c000) | 0x8000;
    background.paletteOffset = 0x200;
    GraphicsLoad_Run(&background);
    GraphicsLoad_Init(&background);
    background.unk8 = -1;
    background.offset = -1;
    background.flags = (background.flags & ~0xf) | 8;
    background.flags |= 0x10;
    background.bankFlags = (background.bankFlags & ~0x1c000) | 0xc000;
    background.task = task;
    background.paletteOffset = 0x200;
    GraphicsLoad_Run(&background);
    Task_Invoke(background.task);
    task = File_Load(data_ov002_022cbe58, 4, 0);
    GraphicsLoad_Init(&sprites);
    unsigned int flags = sprites.flags;
    sprites.unk8 = -1;
    sprites.offset = -1;
    sprites.flags = (flags & ~0xf) | 9;
    sprites.flags |= 0x10;
    sprites.bankFlags &= ~0x1c000;
    sprites.task = task;
    sprites.paletteOffset = 0xe00;
    GraphicsLoad_Run(&sprites);
    Task_Invoke(sprites.task);
}
