#include "game/card_text.h"
#include "game/story_events.h"
#include "game/scene2d.h"

int Duel_IsShadowDuel(void) {
    if (Link_GetKind()) {
        return 0;
    }
    if (gSharedState.duelType == 3) {
        return 0;
    }
    return Story_IsShadowDuel();
}
