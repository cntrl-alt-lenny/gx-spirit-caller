#include "../game/background_load.h"
extern void *File_Load(const char *path, int alignment, int group);
extern void Memory_Free(void *block);
extern char gOv002_TextColourPath[], gOv002_CardInfoNumberFont0Path[], gOv002_CardInfoNumberFont1Path[],
        gOv002_NumFont2Path[], gOv002_InfoIconsPath[];

void Ov002_InitCardInfoGraphics(void *unused0) {
    GraphicsLoadRequest first, second, third, fourth, fifth;

    void *task;
    *(volatile unsigned int *)0x04001010 = 0;
    *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & ~3) | 3;
    *(volatile unsigned short *)0x04001008 = (*(volatile unsigned short *)0x04001008 & 0x43) |
            0x1c80;
    task = File_Load(gOv002_TextColourPath, 4, 0);
    GraphicsLoad_Init(&first);
    first.file = task;
    first.map = -1;
    first.tileOffset = -1;
    first.flags = (first.flags & ~15) | 5;
    first.flags |= 0x10;
    first.placement &= ~0x1c000;
    first.paletteOffset = 0;
    GraphicsLoad_Run(&first);
    Memory_Free(task);
    task = File_Load(gOv002_CardInfoNumberFont0Path, 4, 0);
    GraphicsLoad_Init(&second);
    second.flags = (second.flags & ~15) | 5;
    second.file = task;
    second.map = -1;
    second.tileOffset = 0x2440;
    second.flags |= 0x10;
    second.placement &= ~0x1c000;
    second.paletteOffset = 0x200;
    GraphicsLoad_Run(&second);
    Memory_Free(task);
    task = File_Load(gOv002_CardInfoNumberFont1Path, 4, 0);
    GraphicsLoad_Init(&third);
    third.file = task;
    third.map = -1;
    third.tileOffset = -1;
    third.flags = (third.flags & ~15) | 5;
    third.flags |= 0x10;
    third.placement &= ~0x1c000;
    third.paletteOffset = 0x400;
    GraphicsLoad_Run(&third);
    Memory_Free(task);
    task = File_Load(gOv002_NumFont2Path, 4, 0);
    GraphicsLoad_Init(&fourth);
    fourth.flags = (fourth.flags & ~15) | 5;
    fourth.map = -1;
    fourth.tileOffset = -1;
    fourth.flags |= 0x10;
    fourth.placement &= ~0x1c000;
    fourth.paletteOffset = 0x600;
    fourth.file = task;
    GraphicsLoad_Run(&fourth);
    Memory_Free(task);
    task = File_Load(gOv002_InfoIconsPath, 4, 0);
    GraphicsLoad_Init(&fifth);
    fifth.flags = (fifth.flags & ~15) | 5;
    fifth.file = task;
    fifth.map = -1;
    fifth.tileOffset = 0x2240;
    fifth.flags |= 0x10;
    fifth.placement &= ~0x1c000;
    fifth.paletteOffset = 0x800;
    GraphicsLoad_Run(&fifth);
    Memory_Free(task);
}
