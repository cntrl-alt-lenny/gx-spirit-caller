#include "../game/ov002_effect_steps.h"

int Ov002_CanActivateWithBothDecksNonempty(void) {
    return *(int *)(((char *)&DUEL) + 16) != 0 && *(int *)(((char *)&DUEL) + 2168) != 0;
}
