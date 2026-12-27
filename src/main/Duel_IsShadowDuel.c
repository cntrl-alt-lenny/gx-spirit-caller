#include "game/scene2d.h"

extern int Link_GetKind(void);
extern int func_020196d8(void);

int Duel_IsShadowDuel(void) {
    if (Link_GetKind()) {
        return 0;
    }
    if (gSharedState.duelType == 3) {
        return 0;
    }
    return func_020196d8();
}
