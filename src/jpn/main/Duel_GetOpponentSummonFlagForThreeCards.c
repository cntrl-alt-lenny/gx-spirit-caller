#include "../game/story_events.h"
#include "../game/scene2d.h"

int Duel_GetOpponentSummonFlagForThreeCards(void) {
    return gSharedState.opponentSummonedUriaHamonOrRaviel;
}
