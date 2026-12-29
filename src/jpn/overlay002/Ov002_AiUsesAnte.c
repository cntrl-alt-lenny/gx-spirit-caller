#include "../game/ov002_ai.h"
#include "../game/ov002_card_search.h"

int Ov002_AiUsesAnte(Ov002Effect *effect) {
    return Ov002_CountInHandAtOrAboveLevel(effect->player, 5) > 0;
}
