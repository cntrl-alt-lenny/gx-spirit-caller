#include "../game/ov002_player_fields.h"
#include "game/ov002_areas.h"
#include "../game/ov002_ai.h"

int Ov002_AiUsesLastWill(Ov002Effect *effect) {
    unsigned int flags = gOv002_Duel.players[effect->player & 1].slots[PLAYER_EFFECTS].flags;
    return (flags >> 25) & 1;
}
