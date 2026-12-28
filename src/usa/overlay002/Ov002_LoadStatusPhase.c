#include "game/ov002_status.h"
#include <nitro/types.h>
#include <nitro/mi.h>
#include <nitro/os_format.h>

enum { MAIN_SPRITES = 4 };          /* LAYER_OBJ of scene2d.h */
enum { TILE_ROW = 128 };            /* bytes of the four tiles that are copied together */
#define OBJ_TILES 0x6400000
#define LOCAL_PLAYER (gOv002_DuelInfo[1])

/* One string or number for each phase, used to complete a path. */
typedef struct { int names[6]; } PhaseNames;

extern int GraphicsLoad_Init(Ov002StatusLoad *load);
extern int GraphicsLoad_Run(Ov002StatusLoad *load);
extern void *File_Load(const char *path, int alignment, int group);
struct GraphicsFile;
extern void *GraphicsFile_GetSpriteTiles(struct GraphicsFile *file);
extern void Task_Invoke(void *block);
extern PhaseNames gOv002_StatusPhaseNames, gOv002_PhaseLabelNames;
extern int gOv002_DuelInfo[];
extern s8 gOv002_StatusPhasePathFormat[], gOv002_SmallPhasePathFormat[];

/* Loads the picture of a phase, which depends on whose turn it is, and its small label. */
void Ov002_LoadStatusPhase(Ov002StatusPanel *self, int phase) {
    PhaseNames phaseNames, labelNames;
    s8 path[32];
    Ov002StatusLoad load;
    int row, column;
    char *tiles;

    if (self->visible == 0) {
        return;
    }
    if (self->turnPlayer < 0) {
        return;
    }
    if (phase == 7) {
        return;
    }
    phaseNames = gOv002_StatusPhaseNames;
    labelNames = gOv002_PhaseLabelNames;
    GraphicsLoad_Init(&load);
    OS_SPrintf(path, gOv002_StatusPhasePathFormat, phaseNames.names[phase],
            self->turnPlayer == (LOCAL_PLAYER ^ 1));
    load.file = File_Load((char *)path, 4, 0);
    load.flags = (load.flags & ~0xf) | MAIN_SPRITES;
    load.offset = 0x2e80;
    load.unk10 = -1;                /* no palette */
    GraphicsLoad_Run(&load);
    Task_Invoke(load.file);
    OS_SPrintf(path, gOv002_SmallPhasePathFormat, labelNames.names[phase]);
    load.file = File_Load((char *)path, 4, 0);
    tiles = GraphicsFile_GetSpriteTiles(load.file);
    /* The file stores the label by columns, video memory needs it by rows. */
    for (row = 0; row < 5; row++) {
        for (column = 0; column < 2; column++) {
            MIi_CpuCopyFast((int *)(tiles + (column * 5 + row) * TILE_ROW),
                    (int *)(OBJ_TILES + (row * 2 + column) * TILE_ROW) + 0x2980 / 4, TILE_ROW);
        }
    }
    Task_Invoke(load.file);
}
