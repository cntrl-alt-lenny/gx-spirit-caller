#include "../game/ov002_values.h"
#include "../game/scene2d.h"
#include "../game/ov002_status.h"
#include <nitro/mi.h>
#include <nitro/os_format.h>

struct GraphicsFile;
extern char *GraphicsFile_GetSpriteTiles(struct GraphicsFile *file);

void Ov002_LoadResultBanner(Ov002StatusPanel *self, int result, int unused2) {
    s8 name[32];
    s8 *suffix = 0;
    void *task;
    int y;
    int x;
    char *src;

    if (gSharedState.duelType == 3) {
        switch (result) {
        case 1:
            suffix = gOv002_ResultWinSuffix;
            break;
        case 2:
        case 3:
            suffix = gOv002_ResultLoseSuffix;
            break;
        }
        OS_SPrintf(name, gOv002_PuzzleResultPathFormat, suffix);
    } else {
        switch (result) {
        case 1:
            suffix = gOv002_ResultWinSuffix;
            break;
        case 2:
            suffix = gOv002_ResultLoseSuffix;
            break;
        case 3:
            suffix = gOv002_ResultDrawSuffix;
            break;
        }
        OS_SPrintf(name, gOv002_MatchResultPathFormat, suffix);
    }
    task = File_Load((char *)name, 4, 0);
    src = GraphicsFile_GetSpriteTiles(task);
    for (y = 0; y < 12; y++) {
        for (x = 0; x < 7; x++) {
            MIi_CpuCopyFast((int *)(src + (x * 12 + y) * 128), (int *)(0x6400000 + (y * 7 + x) *
                    128) + 0x11e0, 128);
        }
    }
    Memory_Free(task);
}
