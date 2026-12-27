#include <nitro/os_format.h>

typedef unsigned char  u8;
typedef unsigned short u16;

extern char data_ov002_022cc364[];
extern int File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(void *load);
extern int GraphicsLoad_Run(void *load);
extern void Task_Invoke(int block);

void Ov002_LoadOpponentWaitIcon(int unused0) {
    char path[0x20];
    u8 load[0x28];
    int file;

    OS_SPrintf(path, data_ov002_022cc364);
    file = File_Load(path, 4, 0);
    GraphicsLoad_Init(load);
    *(int *)(load + 0x0) = file;
    *(u16 *)(load + 0x14) = (*(u16 *)(load + 0x14) & ~0xf) | 9;
    *(int *)(load + 0xc) = 0xc980;
    *(short *)(load + 0x10) = -1;
    GraphicsLoad_Run(load);
    Task_Invoke(file);
}
