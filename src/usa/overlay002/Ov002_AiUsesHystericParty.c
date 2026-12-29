#include "../game/ov002_ai.h"
#include "../game/ov002_list_actions.h"

int Ov002_AiUsesHystericParty(Ov002Effect *effect, Ov002Effect *previous) {
    if (Ov002_CountListableCards(effect->player, effect->id, 0) < 2) {
        return 0;
    }
    return Ov002_AiCanPayDiscard(effect, previous);
}
