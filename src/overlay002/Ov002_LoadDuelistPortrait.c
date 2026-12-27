#include "game/ov002_status.h"
#include <nitro/types.h>
#include <nitro/os_format.h>

extern int GraphicsLoad_Init(Ov002StatusLoad *load);
extern int GraphicsLoad_Run(Ov002StatusLoad *load);
extern int File_Exists(void *path);
extern void *File_Load(const char *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int data_ov002_022cd73c[];
extern char gSharedState[], gSave[];
extern s8 *data_ov002_022cc92c[];
extern s8 data_ov002_022cca9c[], data_ov002_022ccabc[], data_ov002_022ccadc[];

void Ov002_LoadDuelistPortrait(Ov002StatusPanel *self, int side, int expression) {
    s8 name[32];
    Ov002StatusLoad cfg;

    void *file;
    self->expressions[side] = expression;
    if (self->visible == 0) {
        return;
    }
    if (self->portraitIds[side] == 0) {
        if (side == (data_ov002_022cd73c[1] ^ 1)) {
            int value = *(int *)(gSharedState + 0xba8);
            OS_SPrintf(name, data_ov002_022cca9c, (((value & 0x3e0) >> 5) - 1) * 10 + (value &
                    0x1f), data_ov002_022cc92c[expression]);
        } else {
            unsigned int value = *(unsigned int *)(gSave + 0xa64);
            OS_SPrintf(name, data_ov002_022cca9c, (((value & 0x3e0) >> 5) - 1) * 10 + (value &
                    0x1f), data_ov002_022cc92c[expression]);
        }
    } else {
        OS_SPrintf(name, data_ov002_022ccabc, self->portraitIds[side],
                data_ov002_022cc92c[expression]);
    }
    if (File_Exists(name) == 0) {
        OS_SPrintf(name, data_ov002_022ccadc);
    }
    file = File_Load((const char *)name, 4, 0);
    GraphicsLoad_Init(&cfg);
    cfg.file = file;
    cfg.flags = (cfg.flags & ~0xf) | 4;
    cfg.offset = side == data_ov002_022cd73c[1] ? 0x400 : 0x1400;
    cfg.unk10 = -1;
    GraphicsLoad_Run(&cfg);
    Task_Invoke(file);
}
