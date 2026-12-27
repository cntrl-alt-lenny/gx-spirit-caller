#include <nitro/g2.h>
#include <nitro/os_format.h>

typedef struct { char pad[0x1c]; unsigned int a:8; unsigned int b:8; } Obj;
typedef struct {
 void *task; int f4; void *src; int dst;
 short size; unsigned short f12; unsigned short flags; unsigned short f16;
 unsigned int mode; char tail[0xc];
} Desc;
typedef struct { unsigned int pad; unsigned int x:3; unsigned int page:2; } State;
extern unsigned char gSharedState[];
extern State gSave;
extern int data_ov002_022cc154[];
extern signed char data_ov002_022cc3d8[], data_ov002_022cc3f8[];
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int GraphicsLoad_Init(Obj *load);
extern int GraphicsLoad_Run(Desc *load);

void Ov002_LoadFieldSpellBackground(void *self, int fieldIdOrIndex) {
    unsigned short tiles[24][32];
    Desc load;
    signed char name[0x20];
    unsigned short *tileMap;
    int page, dx, dy, row, col;

    tileMap = G2S_GetBG0ScrPtr();
    GraphicsLoad_Init((Obj *)&load);
    if (fieldIdOrIndex == 0) {
        fieldIdOrIndex = *(unsigned int *)(gSharedState + 0xb84) % 49;
        OS_SPrintf(name, data_ov002_022cc3d8, data_ov002_022cc154[fieldIdOrIndex]);
    } else {
        OS_SPrintf(name, data_ov002_022cc3f8, fieldIdOrIndex);
    }
    load.task = File_Load(name, 4, 0);
    load.flags = (load.flags & ~15) | 5;
    load.src = tiles;
    load.dst = 0x9fc0;
    load.flags |= 0x10;
    load.mode &= ~0x1c000;
    load.size = 0xe00;
    GraphicsLoad_Run(&load);
    Task_Invoke(load.task);
    page = -(int)gSave.page;
    dx = (page % 2) * 3;
    dy = (page / 2) * 2;
    row = 6;
    do {
        col = 9;
        do {
            tileMap[dx + col + ((row + dy) << 5)] = tiles[row][col];
        } while (++col < 26);
    } while (++row < 20);
}
