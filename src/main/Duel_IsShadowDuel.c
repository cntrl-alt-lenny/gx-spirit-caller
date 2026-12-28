#include "game/scene2d.h"

extern int Link_GetKind(void);
extern int Story_IsShadowDuel(void);

int Duel_IsShadowDuel(void) {
    if (Link_GetKind()) {
        return 0;
    }
    if (gSharedState.duelType == 3) {
        return 0;
    }
    return Story_IsShadowDuel();
}
