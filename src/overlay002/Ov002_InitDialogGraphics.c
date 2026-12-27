#include "game/ov002_dialog.h"
#include <nitro/gx_load.h>

typedef unsigned int u32;
typedef unsigned short u16;
typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct {
    void *task;
    int f4;
    int unk8;
    int offset;
    short paletteOffset;
    u16 f12;
    unsigned short kind:4;
    unsigned short enable:1;
    unsigned short rest:11;
    u16 f16;
    unsigned int lo:14;
    unsigned int mode:3;
    unsigned int hi:15;
    char tail[12];
} Desc;
extern int GraphicsLoad_Init(Obj *load);
extern void *File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Run(Desc *load);
extern void Task_Invoke(void *block);
extern void *data_ov002_022cbab4[];
extern char data_ov002_022cbb70[], data_ov002_022cbb8c[], gTextPalette[];

void Ov002_InitDialogGraphics(Ov002Dialog *self) {
    Desc background, sprites, shared;
    unsigned int i;
    int j;

    void *task;
    self->active = 0;
    self->entries = 0;
    self->cardIds = 0;
    self->options = 0;
    for (j = 0; j < 3; j++) {
        self->buttons[j].active = 0;
        self->buttons[j].pressTicks = 0;
    }
    for (i = 0; i < 6; i++) {
        GraphicsLoad_Init((Obj *)&background);
        background.task = File_Load(data_ov002_022cbab4[i], 4, 0);
        background.kind = 8;
        background.mode = 3;
        background.unk8 = -1;
        background.offset = -1;
        background.paletteOffset = (i + 2) << 9;
        background.enable = 1;
        GraphicsLoad_Run(&background);
        background.kind = 7;
        background.paletteOffset = (i + 2) << 9;
        background.mode = 2;
        GraphicsLoad_Run(&background);
        Task_Invoke(background.task);
    }
    task = File_Load(data_ov002_022cbb70, 4, 0);
    GraphicsLoad_Init((Obj *)&sprites);
    sprites.task = task;
    sprites.kind = 9;
    sprites.offset = -1;
    sprites.enable = 1;
    sprites.paletteOffset = 0xa00;
    GraphicsLoad_Run(&sprites);
    Task_Invoke(task);
    GraphicsLoad_Init((Obj *)&shared);
    shared.task = File_Load(data_ov002_022cbb8c, 4, 0);
    shared.kind = 7;
    shared.unk8 = -1;
    shared.offset = -1;
    shared.mode = 2;
    shared.paletteOffset = 0;
    shared.enable = 1;
    GraphicsLoad_Run(&shared);
    shared.kind = 9;
    shared.mode = 0;
    shared.paletteOffset = 0xc00;
    GraphicsLoad_Run(&shared);
    Task_Invoke(shared.task);
    GXS_LoadBGPltt(gTextPalette, 0, 0x20);
}
