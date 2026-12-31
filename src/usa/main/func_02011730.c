/* Differs from Europe: the European game also returns 0 when gSharedState.duelType is 3. */
#include "../game/card_text.h"
#include "../game/story_events.h"
#include "../game/scene2d.h"

int Duel_IsShadowDuel(void) {
    if (Link_GetKind()) {
        return 0;
    }
    return Story_IsShadowDuel();
}
