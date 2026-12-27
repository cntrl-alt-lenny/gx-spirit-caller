#include "../game/ov002_buttons.h"
#include <nitro/gx_load.h>

extern void Touch_GetPoint(int *out_a, int *out_b);
extern void Touch_GetStartPoint(int *out_a, int *out_b);
extern unsigned int Touch_IsReleased(void);
extern unsigned int Touch_IsHeld(void);
extern void *File_Load(void *path, int alignment, int group);
extern void Task_Invoke(void *block);
extern void *GraphicsFile_GetSpriteTiles(void *file);
extern int Ov002_GetPhaseChoiceMask(void);
extern int Ov002_ConfirmPhaseChoice(void *menu, int phase);
extern int Ov002_HitTestPhaseBar(Ov002PhaseBar *self, int arg1, int arg2, int phaseMask);
extern char data_ov002_022cc710[];

static inline int is_busy(void) {
    return data_ov002_022d0e4c.inputDelay > 0;
}

void Ov002_UpdatePhaseBar(Ov002PhaseBar *bar) {
    int previous = bar->touched;
    int phaseMask;
    int hit;
    int x, y;

    bar->touched = -1;
    if ((unsigned int)is_busy() != 0 || data_ov002_022d0e4c.inputState != 0) {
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
        void *task = File_Load(data_ov002_022cc710, 4, 0);
        char *base = GraphicsFile_GetSpriteTiles(task);
        GXS_LoadOBJ(base + ((bar->touched - 2) << 10), 0x3000, 0x400);
        Task_Invoke(task);
    }
    if (Touch_IsReleased() == 0) {
        return;
    }
    Ov002_ConfirmPhaseChoice(&data_ov002_022d19bc, hit);
}
