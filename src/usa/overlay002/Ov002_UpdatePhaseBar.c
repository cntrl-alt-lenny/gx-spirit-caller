#include "../game/ov002_duel_tables.h"
#include "../game/ov002_buttons.h"
#include <nitro/gx_load.h>

extern void Touch_GetPoint(int *x, int *y);
extern void Touch_GetStartPoint(int *x, int *y);
extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);
extern void *File_Load(const char *path, int alignment, int group);
extern void Task_Invoke(void *block);
struct GraphicsFile;
extern char *GraphicsFile_GetSpriteTiles(struct GraphicsFile *file);
extern int Ov002_GetPhaseChoiceMask(void);
struct SoundEntry;
extern struct SoundEntry *Ov002_ConfirmPhaseChoice(void *menu, int phase);
extern int Ov002_HitTestPhaseBar(Ov002PhaseBar *unused, int x, int y, int phaseMask);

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
        Task_Invoke(file);
    }
    if (Touch_IsReleased() == 0) {
        return;
    }
    Ov002_ConfirmPhaseChoice(&gOv002_ActionMenu, hit);
}
