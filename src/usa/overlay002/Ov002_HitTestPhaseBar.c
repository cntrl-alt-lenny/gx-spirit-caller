#include "../game/ov002_buttons.h"
#include "../game/scene2d.h"

extern const int gOv002_PhaseBarHeights[];

/* Returns the phase whose button on the bar is at the point, out of those in the mask, or -1. */
int Ov002_HitTestPhaseBar(Ov002PhaseBar *unused, int x, int y, int phaseMask) {
    int place = gSave.duelLayout;
    int raised = place / 2;
    int top = (raised != 0) ? 0 : 16;

    if ((place % 2) != 0) {
        if (x <= 232) {
            return -1;
        }
    } else {
        if (x >= 24) {
            return -1;
        }
    }
    {
        int i;
        for (i = 0; i < 6; i++) {
            if (phaseMask & (1 << i)) {
                if (y >= top && y < top + 20) {
                    return i;
                }
            }
            top += gOv002_PhaseBarHeights[i];
        }
    }
    return -1;
}
