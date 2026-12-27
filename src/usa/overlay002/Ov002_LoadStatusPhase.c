#include "game/ov002_status.h"
#include <nitro/types.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef struct { int v[6]; } Table;
extern int GraphicsLoad_Init(Ov002StatusLoad *load);
extern int GraphicsLoad_Run(Ov002StatusLoad *load);
extern void *File_Load(const char *path, int alignment, int group);
extern void *GraphicsFile_GetSpriteTiles(void *file);
extern void Task_Invoke(void *block);
extern Table data_ov002_022ca668, data_ov002_022ca650;
extern int data_ov002_022cd65c[];
extern s8 data_ov002_022cca04[], data_ov002_022cca24[];

void Ov002_LoadStatusPhase(Ov002StatusPanel *self, int phase) {
    Table phaseNames, labelNames;

    s8 name[32];
    Ov002StatusLoad cfg;
    int y, x;
    char *src;
    if (self->visible == 0) {
        return;
    }
    if (self->turnPlayer < 0) {
        return;
    }
    if (phase == 7) {
        return;
    }
    phaseNames = data_ov002_022ca668;
    labelNames = data_ov002_022ca650;
    GraphicsLoad_Init(&cfg);
    OS_SPrintf(name, data_ov002_022cca04, phaseNames.v[phase],
            self->turnPlayer == (data_ov002_022cd65c[1] ^ 1));
    cfg.file = File_Load((char *)name, 4, 0);
    cfg.flags = (cfg.flags & ~0xf) | 4;
    cfg.offset = 0x2e80;
    cfg.unk10 = -1;
    GraphicsLoad_Run(&cfg);
    Task_Invoke(cfg.file);
    OS_SPrintf(name, data_ov002_022cca24, labelNames.v[phase]);
    cfg.file = File_Load((char *)name, 4, 0);
    src = GraphicsFile_GetSpriteTiles(cfg.file);
    for (y = 0; y < 5; y++) {
        for (x = 0; x < 2; x++) {
            MIi_CpuCopyFast((int *)(src + (x * 5 + y) * 128), (int *)(0x6400000 + (y * 2 + x) *
                    128) + 0xa60, 128);
        }
    }
    Task_Invoke(cfg.file);
}
