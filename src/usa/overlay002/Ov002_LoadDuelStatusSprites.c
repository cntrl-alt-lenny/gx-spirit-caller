#include "game/ov002_status.h"
#include <nitro/gx_load.h>

typedef struct { const char *name; int offset; } Entry;
extern Entry data_ov002_022ca680[];
extern char gSharedState[], data_ov002_022cc988[];
extern void *File_Load(const char *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern int GraphicsLoad_Init(Ov002StatusLoad *load);
extern void *GraphicsFile_GetSpriteTiles(void *file);
extern int GraphicsLoad_Run(Ov002StatusLoad *load);
extern int Link_GetKind(void);

void Ov002_LoadDuelStatusSprites(Ov002StatusPanel *unused) {
    Ov002StatusLoad cfg;
    int count = 11;
    int i;

    void *file;
    int index;
    int enabled;
    if (Link_GetKind() != 2) {
        count--;
    }
    for (i = 0; i < count; i++) {
        file = File_Load(data_ov002_022ca680[i].name, 4, 0);
        GraphicsLoad_Init(&cfg);
        cfg.flags = (cfg.flags & ~0xf) | 4;
        cfg.offset = data_ov002_022ca680[i].offset;
        cfg.file = file;
        cfg.unk10 = -(i > 0);
        GraphicsLoad_Run(&cfg);
        Task_Invoke(file);
    }
    enabled = 1;
    if (*(int *)(gSharedState + 0xb88) != 1 && *(int *)(gSharedState + 0xb88) != 2) {
        enabled = 0;
    }
    if (enabled) {
        file = File_Load(data_ov002_022cc988, 4, 0);
        if (*(int *)(gSharedState + 0xb88) == 2) {
            index = 3;
        } else {
            index = *(int *)(gSharedState + 0xb90);
        }
        GX_LoadOBJ((char *)GraphicsFile_GetSpriteTiles(file) + index * 0x100, 0x3380, 0x100);
        Task_Invoke(file);
    }
}
