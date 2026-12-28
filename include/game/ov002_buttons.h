#ifndef GAME_OV002_BUTTONS_H_
#define GAME_OV002_BUTTONS_H_

#include "ov002_view.h"

/* Action menu with the three cached sprite keys and their ages exposed. */
typedef struct Ov002ButtonPanel {
    u16 active;
    Ov002Selection selection;
    int keys[ACTION_BUTTONS];
    u32 ages[ACTION_BUTTONS];
    int actions[ACTION_BUTTONS];
    int opening, current, changed, labelWidth;
    int hover, count, pressed, timer;
} Ov002ButtonPanel;

enum { PHASE_BAR_NONE = 7 };

typedef struct Ov002PhaseBar {
    int player, phase, touched, unkC, scale;
} Ov002PhaseBar;

#endif /* GAME_OV002_BUTTONS_H_ */
