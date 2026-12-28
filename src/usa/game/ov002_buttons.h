#ifndef GAME_OV002_BUTTONS_H_
#define GAME_OV002_BUTTONS_H_

#include "ov002_view.h"

enum { PHASE_BAR_NONE = 7 };

typedef struct Ov002PhaseBar {
    int player, phase, touched, unkC, scale;
} Ov002PhaseBar;

#endif /* GAME_OV002_BUTTONS_H_ */
