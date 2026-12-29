#ifndef GAME_OV002_BUTTONS_H_
#define GAME_OV002_BUTTONS_H_

#include "ov002_view.h"

enum { PHASE_BAR_NONE = 7 };

typedef struct Ov002PhaseBar {
    int player, phase, touched, unkC, scale;
} Ov002PhaseBar;

void Ov002_DrawPhaseBar(Ov002PhaseBar *bar);
int Ov002_HitTestPhaseBar(Ov002PhaseBar *unused, int x, int y, int phaseMask);
void Ov002_InitPhaseBar(Ov002PhaseBar *bar);
void Ov002_SetPhaseBar(Ov002PhaseBar *bar, int player, int phase);
void Ov002_UpdatePhaseBar(Ov002PhaseBar *bar);

extern Ov002PhaseBar gOv002_PhaseBar;

#endif /* GAME_OV002_BUTTONS_H_ */
