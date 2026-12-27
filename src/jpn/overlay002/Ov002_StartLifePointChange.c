#include "game/ov002_status.h"

typedef signed long s32;

extern int data_ov002_022cca98;
extern int data_ov002_022ccab4;
extern int File_Load(int *path, int alignment, int group);
extern int GraphicsLoad_Init(void *load);
extern int GraphicsLoad_Run(void *load);
extern void Task_Invoke(int block);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

void Ov002_StartLifePointChange(Ov002StatusPanel *self, s32 side, int delta, int mode) {
    char load[0x28];

    if (delta == 0) {
        return;
    }
    self->change[side] = delta;
    self->changeMode = mode;
    self->changeTimer = 0x100;
    if (mode != LIFE_BATTLE) {
        self->remaining[side] = delta;
    }
    if (mode != LIFE_SET_TOTAL) {
        int task;
        unsigned short flags;
        int *path;
        if (mode == 0) {
            path = &data_ov002_022cca98;
        } else {
            path = &data_ov002_022ccab4;
        }
        task = File_Load(path, 4, 0);
        GraphicsLoad_Init(load);
        flags = *(unsigned short *)(load + 0x14);
        flags = (flags & ~0xf) | 4;
        *(int *)(load + 0) = task;
        *(unsigned short *)(load + 0x14) = flags;
        *(int *)(load + 0xc) = 0x4780;
        *(unsigned short *)(load + 0x10) = 0;
        GraphicsLoad_Run(load);
        Task_Invoke(task);
    }
    switch (self->changeMode) {
    case 1:
    case 2: {
        int a = 0x39;
        int b = a - 0x3a;
        Sound_PlayEffect(a, b, 0, 1);
        return;
    }
    case 3: {
        int a = 0x4b;
        int b = a - 0x4c;
        Sound_PlayEffect(a, b, 0, 1);
        return;
    }
    case 0: {
        int a = 0x40;
        int b = a - 0x41;
        Sound_PlayEffect(a, b, 0, 1);
        break;
    }
    default:
        break;
    }
}
