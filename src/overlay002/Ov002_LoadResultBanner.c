#include "game/ov002_status.h"
#include <nitro/types.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

typedef struct { char pad[0xb88]; int mode; } GameState;
extern GameState gSharedState;
extern s8 gOv002_ResultBannerSuffix1[], gOv002_ResultBannerSuffix2[], gOv002_PuzzleResultPathFormat[],
        gOv002_ResultDrawSuffix[], gOv002_MatchResultPathFormat[];
extern void *File_Load(const char *path, int alignment, int group);
struct GraphicsFile;
extern char *GraphicsFile_GetSpriteTiles(struct GraphicsFile *file);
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
            suffix = gOv002_ResultBannerSuffix1;
            break;
        case 2:
        case 3:
            suffix = gOv002_ResultBannerSuffix2;
            break;
        }
        OS_SPrintf(name, gOv002_PuzzleResultPathFormat, suffix);
    } else {
        switch (result) {
        case 1:
            suffix = gOv002_ResultBannerSuffix1;
            break;
        case 2:
            suffix = gOv002_ResultBannerSuffix2;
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
    Task_Invoke(task);
}
