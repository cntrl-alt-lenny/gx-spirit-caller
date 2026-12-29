#include "../game/ov002_duel_tables.h"
#include "../game/ov002_buttons.h"
#include <nitro/gx_load.h>
#include "../game/ov002_field_selection.h"
#include "../game/ov002_turn.h"
#include "../game/scene2d.h"

extern void Touch_GetStartPoint(int *x, int *y);
struct GraphicsFile;
extern char *GraphicsFile_GetSpriteTiles(struct GraphicsFile *file);
struct SoundEntry;

static inline int IsInputDelayed(void) {
    return gOv002_DuelScene.inputDelay > 0;
}

/* Highlights the phase button under a touch that began on it; releasing there chooses it. */
void Ov002_UpdatePhaseBar(Ov002PhaseBar *bar) {
    int previous = bar->touched;
    int phaseMask;
    int hit;
    int x, y;

    bar->touched = -1;
    if ((unsigned int)IsInputDelayed() != 0 || gOv002_DuelScene.inputState != 0) {
        return;
    }
    phaseMask = Ov002_GetPhaseChoiceMask();
    if (phaseMask == 0) {
        return;
    }
    if (Touch_IsHeld() == 0 && Touch_IsReleased() == 0) {
        return;
    }
    Touch_GetStartPoint(&x, &y);
    hit = Ov002_HitTestPhaseBar(bar, x, y, phaseMask);
    if (hit < 0) {
        return;
    }
    Touch_GetPoint(&x, &y);
    if (hit != Ov002_HitTestPhaseBar(bar, x, y, phaseMask)) {
        return;
    }
    bar->touched = hit;
    if (previous != hit) {
        void *file = File_Load(gOv002_PhaseBarTouchedPath.path, 4, 0);
        char *tiles = GraphicsFile_GetSpriteTiles(file);
        GXS_LoadOBJ(tiles + ((bar->touched - 2) << 10), 0x3000, 0x400);
        Memory_Free(file);
    }
    if (Touch_IsReleased() == 0) {
        return;
    }
    Ov002_ConfirmPhaseChoice(&gOv002_ActionMenu, hit);
}
