#include "game/ov002_status.h"
#include <nitro/types.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef struct { char pad[0xb88]; int mode; } GameState;
extern GameState gSharedState;
extern s8 data_ov002_022cca44[], data_ov002_022cca48[], data_ov002_022cca50[],
        data_ov002_022cca70[], data_ov002_022cca78[];
extern void *File_Load(const char *path, int alignment, int group);
extern void *GraphicsFile_GetSpriteTiles(void *file);
extern void Task_Invoke(void *block);

void Ov002_LoadResultBanner(Ov002StatusPanel *self, int result, int unused2) {
    s8 name[32];
    s8 * suffix = 0;
    void *task;
    int y;
    int x;
    char *src;

    if (gSharedState.mode == 3) {
        switch (result) {
        case 1:
            suffix = data_ov002_022cca44;
            break;
        case 2:
        case 3:
            suffix = data_ov002_022cca48;
            break;
        }
        OS_SPrintf(name, data_ov002_022cca50, suffix);
    } else {
        switch (result) {
        case 1:
            suffix = data_ov002_022cca44;
            break;
        case 2:
            suffix = data_ov002_022cca48;
            break;
        case 3:
            suffix = data_ov002_022cca70;
            break;
        }
        OS_SPrintf(name, data_ov002_022cca78, suffix);
    }
    task = File_Load((char *)name, 4, 0);
    src = GraphicsFile_GetSpriteTiles(task);
    for (y = 0; y < 12; y++) {
        for (x = 0; x < 7; x++) {
            MIi_CpuCopyFast((int *)(src + (x * 12 + y) * 128), (int *)(0x6400000 + (y * 7 + x) *
                    128) + 0x11e0, 128);
        }
    }
    Task_Invoke(task);
}
