#include "../game/ov002_player_fields.h"
#include "game/ov002_areas.h"
#include "../game/ov002_ai.h"
#include "../game/ov002_card_search.h"

int Ov002_AiUsesBigEvolutionPill(Ov002Effect *effect) {
    unsigned int flags = gOv002_Duel.players[effect->player & 1].slots[PLAYER_EFFECTS].flags;
    if ((flags >> 17) & 1) {
        return 0;
    }
    return Ov002_CountInHandAtOrAboveLevel(effect->player, 5) != 0;
}
