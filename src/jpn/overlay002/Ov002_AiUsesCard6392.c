#include "../game/ov002_player_fields.h"
#include "../game/ov002_ai.h"

int Ov002_AiUsesCard6392(Ov002Effect *effect) {
    int targetCount = Ov002_CountFittingSlotsOf(effect, 1 - effect->player);
    unsigned threshold = gOv002_Duel.players[effect->player & 1].slots[effect->slot].counter;
    return (unsigned)targetCount >= threshold;
}
