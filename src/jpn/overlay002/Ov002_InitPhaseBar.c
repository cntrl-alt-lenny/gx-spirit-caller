#include "../game/ov002_buttons.h"

typedef unsigned char  u8;
typedef unsigned short u16;

extern char data_ov002_022cc6bc[];
extern int File_Load(void *path, int alignment, int group);
extern int GraphicsLoad_Init(void *load);
extern int GraphicsLoad_Run(void *load);
extern void Task_Invoke(int block);

void Ov002_InitPhaseBar(Ov002PhaseBar *bar) {
    u8 load[0x28];
    int file;

    bar->phase = PHASE_BAR_NONE;
    file = File_Load(data_ov002_022cc6bc, 4, 0);
    GraphicsLoad_Init(load);
    *(u16 *)(load + 0x14) = (*(u16 *)(load + 0x14) & ~0xf) | 9;
    *(int *)(load + 0x0) = file;
    *(int *)(load + 0xc) = 0x1400;
    *(u16 *)(load + 0x14) = *(u16 *)(load + 0x14) | 0x10;
    *(u16 *)(load + 0x10) = 0x200;
    GraphicsLoad_Run(load);
    Task_Invoke(file);
}
