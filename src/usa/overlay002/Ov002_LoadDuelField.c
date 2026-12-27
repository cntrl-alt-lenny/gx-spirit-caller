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
extern int data_ov002_022cc060[];
extern signed char data_ov002_022cc288[], data_ov002_022cc2a8[], data_ov002_022cc2c8[];
extern unsigned char data_ov002_022d008c[];
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int GraphicsLoad_Init(Obj *load);
extern int GraphicsLoad_Run(Desc *load);
extern void func_02094688(const void *, void *, unsigned int);
extern void Ov002_LoadFieldSpellBackground(void *self, int fieldIdOrIndex);

void Ov002_LoadDuelField(void *self) {
    unsigned short tiles[0x303];
    Desc bg1;
    signed char bg1Path[0x20];
    Desc bg0;
    signed char bg0Path[0x20];
    signed char spritePath[0x20];
    Desc sprites;
    int fieldIndex;
    unsigned short *pixels;
    int page;

    void *task;
    unsigned int enables;
    fieldIndex = data_ov002_022cc060[*(unsigned int *)(gSharedState + 0xb84) % 49];
    *(volatile unsigned int *)0x04001014 = 0;
    *(volatile unsigned short *)0x0400100a = (*(volatile unsigned short *)0x0400100a & ~3) | 3;
    *(volatile unsigned short *)0x0400100a = (*(volatile unsigned short *)0x0400100a & 0x43) |
            0x1d80;
    GraphicsLoad_Init((Obj *)&bg1);
    OS_SPrintf(bg1Path, data_ov002_022cc288, fieldIndex);
    bg1.task = File_Load(bg1Path, 4, 0);
    pixels = tiles;
    bg1.flags = (bg1.flags & ~15) | 6;
    bg1.src = pixels;
    bg1.flags |= 0x10;
    bg1.mode = (bg1.mode & ~0x1c000) | 0x4000;
    bg1.dst = 0x27c0;
    bg1.size = 0xa00;
    GraphicsLoad_Run(&bg1);
    Task_Invoke(bg1.task);
    if (gSave.page & 2) {
        func_02094688(tiles + 0x40, G2S_GetBG1ScrPtr(), 0x580);
        func_02094688(pixels, (char *)G2S_GetBG1ScrPtr() + 0x580, 0x80);
    } else {
        func_02094688(pixels, G2S_GetBG1ScrPtr(), 0x600);
    }
    *(volatile unsigned int *)0x04001010 = 0;
    *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & ~3) | 3;
    *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & 0x43) |
            0x1c80;
    G2S_GetBG0ScrPtr();
    GraphicsLoad_Init((Obj *)&bg0);
    OS_SPrintf(bg0Path, data_ov002_022cc2a8, fieldIndex);
    task = File_Load(bg0Path, 4, 0);
    bg0.flags = (bg0.flags & ~15) | 5;
    bg0.src = pixels;
    bg0.dst = 0x77c0;
    bg0.task = task;
    bg0.flags |= 0x10;
    bg0.mode &= ~0x1c000;
    bg0.size = 0xc00;
    GraphicsLoad_Run(&bg0);
    Task_Invoke(bg0.task);
    tiles[0x302] = 0;
    tiles[0x301] = 0;
    tiles[0x300] = 0;
    page = gSave.page;
    if (page & 2) {
        func_02094688(tiles + ((page % 2) * 3 + 0x40), G2S_GetBG0ScrPtr(), 0x580);
        page = gSave.page;
        func_02094688(tiles + (page % 2) * 3, (char *)G2S_GetBG0ScrPtr() + 0x580, 0x80);
    } else {
        func_02094688(tiles + (page % 2) * 3, G2S_GetBG0ScrPtr(), 0x600);
    }
    Ov002_LoadFieldSpellBackground(self, *(int *)(data_ov002_022d008c + 0xdc));
    enables = (*(volatile unsigned int *)0x04001000 & 0x1f00) >> 8;
    *(volatile unsigned int *)0x04001000 = (*(volatile unsigned int *)0x04001000 & ~0x1f00) |
            ((enables | 3) << 8);
    OS_SPrintf(spritePath, data_ov002_022cc2c8, (int)gSave.page % 2);
    task = File_Load(spritePath, 4, 0);
    GraphicsLoad_Init((Obj *)&sprites);
    sprites.task = task;
    sprites.flags = (sprites.flags & ~15) | 9;
    sprites.dst = 0x8780;
    sprites.size = 0x180;
    GraphicsLoad_Run(&sprites);
    Task_Invoke(task);
}
