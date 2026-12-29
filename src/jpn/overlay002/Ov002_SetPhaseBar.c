#include "../game/ov002_turn.h"
#include "../game/ov002_buttons.h"
#include <nitro/gx_load.h>

enum { PHASE_TILE_BYTES = 0x400, PHASE_TILE_OFFSET = 0x2c00 };

extern void *File_Load(const char *path, int alignment, int group);
struct GraphicsFile;
extern char *GraphicsFile_GetSpriteTiles(struct GraphicsFile *file);
extern void Memory_Free(void *block);
extern char gOv002_PlayerPhaseBarPath[];
extern char gOv002_OpponentPhaseBarPath[];

void Ov002_SetPhaseBar(Ov002PhaseBar *bar, int player, int phase) {
    if (bar->player != player) {
        int initial = (bar->player < 0) ? 1 : 0;
        bar->scale = 0x100 - (initial << 7);
        bar->player = player;
        bar->phase = PHASE_BAR_NONE;
    }
    if (bar->phase == phase) {
        return;
    }
    bar->phase = phase;
    if (phase == PHASE_BAR_NONE) {
        return;
    }
    const char *path = bar->player == DUEL_INFO.localPlayer ?
            gOv002_PlayerPhaseBarPath : gOv002_OpponentPhaseBarPath;
    struct GraphicsFile *file = File_Load(path, 4, 0);
    char *base = GraphicsFile_GetSpriteTiles(file);

    GXS_LoadOBJ(base + phase * PHASE_TILE_BYTES, PHASE_TILE_OFFSET, PHASE_TILE_BYTES);
    Memory_Free(file);
}
